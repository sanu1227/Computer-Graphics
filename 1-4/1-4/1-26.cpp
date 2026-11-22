// 실습 26: Cube and Pyramid Lighting
// 이 파일 하나만 빌드한다. 셰이더도 파일 안에 포함한다.
// 링크: opengl32.lib glew32.lib glfw3.lib / C++17 이상, x64.
// 읽는 순서: ResetObjects -> KeyCallback -> UpdateAnimation -> DrawScene.
#include <GL/glew.h>
#include <GL/glfw3.h>
#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>
#include <GL/glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Vertex { glm::vec3 position, normal; };
struct Mesh { GLuint vao = 0, vbo = 0; GLsizei count = 0; GLenum mode = GL_TRIANGLES; };
Mesh cubeMesh;
GLuint program = 0;
GLint modelLocation, viewProjectionLocation, normalLocation, colorLocation;
GLint lightPositionLocation, lightColorLocation, eyeLocation, lightOnLocation, unlitLocation;
int framebufferWidth = 1000, framebufferHeight = 750;
glm::vec3 cameraPosition, cameraTarget(0);
bool lightOn = true;
float lightAngle = 0, lightRadius = 4, lightHeight = 0;
int lightOrbit = 0, lightColorIndex = -1;
const glm::vec3 lightColors[] = {
    {1.0f, 0.30f, 0.22f}, {0.25f, 1.0f, 0.40f}, {0.30f, 0.45f, 1.0f}
};

glm::mat4 T(glm::vec3 p) { return glm::translate(glm::mat4(1), p); }
glm::mat4 S(glm::vec3 s) { return glm::scale(glm::mat4(1), s); }
glm::mat4 R(float degrees, glm::vec3 axis = {0, 1, 0})
{
    return glm::rotate(glm::mat4(1), glm::radians(degrees), axis);
}
float WrapAngle(float angle)
{
    return std::fmod(std::fmod(angle, 360.0f) + 360.0f, 360.0f);
}
glm::vec3 GetLightPosition()
{
    float angle = glm::radians(lightAngle);
    return {lightRadius * std::sin(angle), lightHeight, lightRadius * std::cos(angle)};
}
glm::vec3 GetLightColor()
{
    return lightColorIndex < 0 ? glm::vec3(1) : lightColors[lightColorIndex];
}

// 평면의 세 정점은 바깥에서 볼 때 반시계 방향으로 나열한다.
// 육면체/사각뿔은 면마다 같은 법선을 사용하여 평평한 면을 유지한다.
void AddTriangle(std::vector<Vertex>& vertices, glm::vec3 a, glm::vec3 b, glm::vec3 c)
{
    glm::vec3 normal = glm::normalize(glm::cross(b - a, c - a));
    vertices.insert(vertices.end(), {{a, normal}, {b, normal}, {c, normal}});
}
std::vector<Vertex> MakeCubeVertices()
{
    const glm::vec3 p[] = {
        {-.5f,-.5f,.5f}, {.5f,-.5f,.5f}, {.5f,.5f,.5f}, {-.5f,.5f,.5f},
        {-.5f,-.5f,-.5f}, {.5f,-.5f,-.5f}, {.5f,.5f,-.5f}, {-.5f,.5f,-.5f}
    };
    const int faces[6][4] = {{0,1,2,3},{1,5,6,2},{5,4,7,6},{4,0,3,7},{3,2,6,7},{4,5,1,0}};
    std::vector<Vertex> vertices;
    for (const auto& f : faces)
    {
        AddTriangle(vertices, p[f[0]], p[f[1]], p[f[2]]);
        AddTriangle(vertices, p[f[0]], p[f[2]], p[f[3]]);
    }
    return vertices;
}
void UploadMesh(Mesh& mesh, const std::vector<Vertex>& vertices, GLenum mode = GL_TRIANGLES)
{
    mesh.count = static_cast<GLsizei>(vertices.size());
    mesh.mode = mode;
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
}
void DeleteMesh(Mesh& mesh)
{
    glDeleteBuffers(1, &mesh.vbo);
    glDeleteVertexArrays(1, &mesh.vao);
    mesh = Mesh{};
}
GLuint CompileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char log[2048]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << log << '\n';
        glDeleteShader(shader);
        throw std::runtime_error("셰이더 컴파일 실패");
    }
    return shader;
}
void InitRenderer()
{
    const char* vertexSource = R"GLSL(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
uniform mat4 model, viewProjection;
uniform mat3 normalMatrix;
out vec3 worldPosition, worldNormal;
void main() {
    vec4 world = model * vec4(position, 1.0);
    worldPosition = world.xyz;
    worldNormal = normalMatrix * normal;
    gl_Position = viewProjection * world;
}
)GLSL";
    const char* fragmentSource = R"GLSL(#version 330 core
in vec3 worldPosition, worldNormal;
uniform vec3 objectColor, lightPosition, lightColor, eyePosition;
uniform bool lightOn;
uniform int unlit;
out vec4 fragmentColor;
void main() {
    vec3 N = normalize(worldNormal);
    if (unlit != 0) {
        // 궤도는 고정색, 광원 표시는 자체 발광색에 면 구분만 더한다.
        float shade = unlit == 2 ? 0.65 + 0.35 * max(dot(N, normalize(vec3(1,2,3))), 0.0) : 1.0;
        fragmentColor = vec4(objectColor * shade, 1.0);
        return;
    }
    vec3 color = 0.10 * objectColor; // 광원이 꺼져도 약한 환경광은 남는다.
    if (lightOn) {
        vec3 offset = lightPosition - worldPosition;
        float distanceSquared = max(dot(offset, offset), 0.0001);
        vec3 L = offset * inversesqrt(distanceSquared);
        vec3 V = normalize(eyePosition - worldPosition);
        float diffuse = max(dot(N, L), 0.0);
        float specular = diffuse > 0.0 ? pow(max(dot(V, reflect(-L, N)), 0.0), 48.0) : 0.0;
        float attenuation = 1.0 / (1.0 + 0.012 * distanceSquared);
        color += attenuation * lightColor * (0.95 * diffuse * objectColor + 0.45 * specular);
    }
    fragmentColor = vec4(color, 1.0);
}
)GLSL";
    GLuint vertex = CompileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragment = 0;
    try { fragment = CompileShader(GL_FRAGMENT_SHADER, fragmentSource); }
    catch (...) { glDeleteShader(vertex); throw; }
    program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char log[2048]{};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::cerr << log << '\n';
        throw std::runtime_error("셰이더 연결 실패");
    }
    modelLocation = glGetUniformLocation(program, "model");
    viewProjectionLocation = glGetUniformLocation(program, "viewProjection");
    normalLocation = glGetUniformLocation(program, "normalMatrix");
    colorLocation = glGetUniformLocation(program, "objectColor");
    lightPositionLocation = glGetUniformLocation(program, "lightPosition");
    lightColorLocation = glGetUniformLocation(program, "lightColor");
    eyeLocation = glGetUniformLocation(program, "eyePosition");
    lightOnLocation = glGetUniformLocation(program, "lightOn");
    unlitLocation = glGetUniformLocation(program, "unlit");
    UploadMesh(cubeMesh, MakeCubeVertices());
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}
glm::mat4 GetViewTransform()
{
    glm::vec3 direction = glm::normalize(cameraTarget - cameraPosition);
    // 카메라가 중심 바로 위에 있어도 lookAt의 up과 시선이 평행해지지 않는다.
    glm::vec3 up = std::abs(direction.y) > 0.99f ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0);
    return glm::lookAt(cameraPosition, cameraTarget, up);
}
void BeginFrame()
{
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(program);
    float aspect = static_cast<float>(std::max(framebufferWidth, 1)) / std::max(framebufferHeight, 1);
    glm::mat4 viewProjection = glm::perspective(glm::radians(50.0f), aspect, .1f, 200.0f) * GetViewTransform();
    glm::vec3 lightPosition = GetLightPosition(), lightColor = GetLightColor();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, glm::value_ptr(viewProjection));
    glUniform3fv(lightPositionLocation, 1, glm::value_ptr(lightPosition));
    glUniform3fv(lightColorLocation, 1, glm::value_ptr(lightColor));
    glUniform3fv(eyeLocation, 1, glm::value_ptr(cameraPosition));
    glUniform1i(lightOnLocation, lightOn);
}
void DrawMesh(const Mesh& mesh, const glm::mat4& model, glm::vec3 color, int unlit = 0)
{
    // 비균일 확대를 하는 탱크도 법선이 올바른 방향을 유지하도록 역전치 행렬을 쓴다.
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(normalLocation, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glUniform3fv(colorLocation, 1, glm::value_ptr(color));
    glUniform1i(unlitLocation, unlit);
    glBindVertexArray(mesh.vao);
    glDrawArrays(mesh.mode, 0, mesh.count);
}
void DrawLight()
{
    DrawMesh(cubeMesh, T(GetLightPosition()) * S(glm::vec3(.3f)),
             lightOn ? GetLightColor() : glm::vec3(.15f), 2);
}
void FramebufferSizeCallback(GLFWwindow*, int width, int height)
{
    framebufferWidth = width;
    framebufferHeight = height;
}

Mesh pyramidMesh, orbitMesh;
bool usePyramid = false, objectRotating = false;
float objectAngle = 0;
constexpr float MinLightRadius = 2.2f, MaxLightRadius = 5.5f;

std::vector<Vertex> MakePyramidVertices()
{
    std::vector<Vertex> vertices;
    glm::vec3 a(-.5f,-.5f,.5f), b(.5f,-.5f,.5f), c(.5f,-.5f,-.5f), d(-.5f,-.5f,-.5f);
    glm::vec3 top(0,.7f,0);
    AddTriangle(vertices, a, b, top);
    AddTriangle(vertices, b, c, top);
    AddTriangle(vertices, c, d, top);
    AddTriangle(vertices, d, a, top);
    AddTriangle(vertices, a, d, c);
    AddTriangle(vertices, a, c, b);
    return vertices;
}
void InitScene()
{
    UploadMesh(pyramidMesh, MakePyramidVertices());
    std::vector<Vertex> circle;
    for (int i = 0; i < 128; ++i)
    {
        float angle = glm::radians(i * 360.0f / 128);
        circle.push_back({{std::sin(angle), 0, std::cos(angle)}, {0,1,0}});
    }
    UploadMesh(orbitMesh, circle, GL_LINE_LOOP);
}
void DeleteScene() { DeleteMesh(pyramidMesh); DeleteMesh(orbitMesh); }
void ResetObjects()
{
    cameraPosition = {6, 4.5f, 10};
    cameraTarget = {0, 0, 0};
    lightOn = true;
    lightAngle = 70;
    lightRadius = 3.4f;
    lightHeight = 0;
    lightOrbit = 0;
    lightColorIndex = -1;
    usePyramid = objectRotating = false;
    objectAngle = 0;
}
void KeyCallback(GLFWwindow* window, int key, int, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    if (action == GLFW_REPEAT && key != GLFW_KEY_Z) return;
    int direction = (mods & GLFW_MOD_SHIFT) ? -1 : 1;
    if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, true);
    else if (key == GLFW_KEY_N) usePyramid = !usePyramid;
    else if (key == GLFW_KEY_M) lightOn = !lightOn;
    else if (key == GLFW_KEY_Y) objectRotating = !objectRotating;
    // PDF의 양/음 공전은 r/Shift+r로 구분한다. 같은 방향 키를 다시 누르면 정지한다.
    else if (key == GLFW_KEY_R) lightOrbit = lightOrbit == direction ? 0 : direction;
    else if (key == GLFW_KEY_Z)
        lightRadius = std::clamp(lightRadius - .2f * direction, MinLightRadius, MaxLightRadius);
    else if (key == GLFW_KEY_I) ResetObjects();
}
void UpdateAnimation(float deltaTime)
{
    if (objectRotating) objectAngle = WrapAngle(objectAngle + 40 * deltaTime);
    lightAngle = WrapAngle(lightAngle + lightOrbit * 45 * deltaTime);
}
glm::mat4 GetOrbitTransform()
{
    // 조명과 궤도가 같은 반지름을 사용하므로 z/Z로 이동해도 항상 원 위에 있다.
    return T({0, lightHeight, 0}) * S({lightRadius, 1, lightRadius});
}
void DrawScene()
{
    BeginFrame();
    DrawMesh(usePyramid ? pyramidMesh : cubeMesh, R(objectAngle) * S(glm::vec3(2)), {.12f,1,.08f});
    DrawMesh(orbitMesh, GetOrbitTransform(), {.10f,.35f,.10f}, 1);
    DrawLight();
}
void PrintControls()
{
    std::cout << "n: 육면체/사각뿔, m: 조명 켜기/끄기, y: 객체 자전/정지\n"
        << "r/R: 조명 양/음 공전 (같은 방향 키로 정지), z/Z: 조명 가까이/멀리\n"
        << "i: 초기화, q/Esc: 종료. 대문자는 Shift와 함께 누릅니다.\n";
}

int main()
{
    if (!glfwInit()) { std::cerr << "GLFW 초기화 실패\n"; return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(1000, 750, "1-26 Cube and Pyramid Lighting", nullptr, nullptr);
    if (!window) { std::cerr << "창 생성 실패\n"; glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW 초기화 실패\n";
        glfwDestroyWindow(window); glfwTerminate(); return 1;
    }
    // 일부 드라이버에서 GLEW가 Core Profile 확장을 조회하며 남기는 오류를 비운다.
    while (glGetError() != GL_NO_ERROR) {}
    glfwSwapInterval(1);
    int result = 0;
    try
    {
        InitRenderer();
        InitScene();
        ResetObjects();
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
        glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
        glfwSetKeyCallback(window, KeyCallback);
        PrintControls();
        double previousTime = glfwGetTime();
        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            double now = glfwGetTime();
            float deltaTime = std::clamp(static_cast<float>(now - previousTime), 0.0f, .1f);
            previousTime = now;
            if (framebufferWidth <= 0 || framebufferHeight <= 0)
            {
                glfwWaitEventsTimeout(.05);
                continue;
            }
            UpdateAnimation(deltaTime);
            DrawScene();
            glfwSwapBuffers(window);
        }
    }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; result = 1; }
    DeleteScene();
    DeleteMesh(cubeMesh);
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}

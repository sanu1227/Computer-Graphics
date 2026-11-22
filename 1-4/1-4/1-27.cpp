// 실습 27: Three Spheres Lighting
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

Mesh sphereMesh;
const glm::vec3 spherePositions[] = {{0,0,0}, {-2.8f,-.25f,.2f}, {3.1f,0,-.2f}};
const float sphereRadii[] = {.9f, .6f, 1.25f};
const glm::vec3 sphereColors[] = {{.08f,.95f,.12f}, {.10f,.15f,1}, {1,.08f,.06f}};

std::vector<Vertex> MakeSphereVertices()
{
    constexpr int Rows = 32, Columns = 64;
    auto point = [](int row, int column) {
        float latitude = glm::radians(-90.0f + 180.0f * row / Rows);
        float longitude = glm::radians(360.0f * column / Columns);
        return glm::vec3(std::cos(latitude) * std::cos(longitude), std::sin(latitude),
                         std::cos(latitude) * std::sin(longitude));
    };
    std::vector<Vertex> vertices;
    auto triangle = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c) {
        // 구의 법선은 중심에서 정점으로 향하는 단위 벡터이다. 면 사이를 부드럽게 보간한다.
        vertices.insert(vertices.end(), {{a,a}, {b,b}, {c,c}});
    };
    for (int row = 0; row < Rows; ++row)
        for (int column = 0; column < Columns; ++column)
        {
            glm::vec3 a = point(row,column), b = point(row,column+1);
            glm::vec3 c = point(row+1,column+1), d = point(row+1,column);
            // 극점의 겹치는 두 정점으로 넓이가 0인 삼각형을 만들지 않는다.
            if (row != 0) triangle(a,c,b);
            if (row != Rows-1) triangle(a,d,c);
        }
    return vertices;
}
void InitScene() { UploadMesh(sphereMesh, MakeSphereVertices()); }
void DeleteScene() { DeleteMesh(sphereMesh); }
void ResetObjects()
{
    cameraPosition = {0, 2, 12};
    cameraTarget = {0,0,0};
    lightOn = true;
    lightRadius = 5.8f;
    lightAngle = 32;
    lightHeight = 2.5f;
    lightOrbit = 0;
    lightColorIndex = -1;
}
void KeyCallback(GLFWwindow* window, int key, int, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    if (action == GLFW_REPEAT && key != GLFW_KEY_R) return;
    int direction = (mods & GLFW_MOD_SHIFT) ? -1 : 1;
    if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, true);
    else if (key == GLFW_KEY_C) lightColorIndex = (lightColorIndex + 1) % 3;
    // 27번은 키를 누를 때마다 10도 회전한다. 누르고 있으면 반복 이동한다.
    else if (key == GLFW_KEY_R) lightAngle = WrapAngle(lightAngle + 10 * direction);
    else if (key == GLFW_KEY_I) ResetObjects();
}
void UpdateAnimation(float) {}
void DrawScene()
{
    BeginFrame();
    for (int i = 0; i < 3; ++i)
        DrawMesh(sphereMesh, T(spherePositions[i]) * S(glm::vec3(sphereRadii[i])), sphereColors[i]);
    DrawLight();
}
void PrintControls()
{
    std::cout << "c: 조명 색 변경 (빨강/초록/파랑, 시작은 흰색)\n"
        << "r/R: 조명 양/음 방향 10도 공전 (누르고 있으면 반복)\n"
        << "i: 초기화, q/Esc: 종료. 대문자는 Shift와 함께 누릅니다.\n";
}

int main()
{
    if (!glfwInit()) { std::cerr << "GLFW 초기화 실패\n"; return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(1000, 750, "1-27 Three Spheres Lighting", nullptr, nullptr);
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

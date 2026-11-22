// 실습 28: Tank Lighting and Camera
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

glm::vec3 tankPosition(0);
constexpr float floorHalfSize = 7, tankMargin = 3.5f;
bool animateBase = false, animateCenter = false, animateGuns = false, animatePoles = false;
bool swapping = false;
float baseTime = 0, centerAngle = 0, gunTime = 0, poleTime = 0;
float swapProgress = 0, swapStart = 0, swapTarget = 0, swapTime = 0;
int cameraOrbit = 0;
const glm::vec3 partColors[9] = {
    {.2f,.3f,.4f}, {.35f,.3f,.45f}, {.25f,.6f,.4f}, {.75f,.85f,.25f}, {.25f,.75f,.8f},
    {.95f,.55f,.15f}, {.85f,.3f,.2f}, {.85f,.3f,.7f}, {.55f,.4f,.9f}
};
void InitScene() {}
void DeleteScene() {}
void ResetObjects()
{
    tankPosition = glm::vec3(0);
    animateBase = animateCenter = animateGuns = animatePoles = swapping = false;
    baseTime = centerAngle = gunTime = poleTime = 0;
    swapProgress = swapStart = swapTarget = swapTime = 0;
    cameraPosition = {11,9,15};
    cameraTarget = {0,.8f,0};
    cameraOrbit = 0;
    lightOn = true;
    lightRadius = std::sqrt(34.0f);
    lightAngle = glm::degrees(std::atan2(5.0f, -3.0f));
    lightHeight = 6;
    lightOrbit = 0;
    lightColorIndex = -1;
}
float GetBaseHeight()
{
    return 0.6f + 0.2f * std::sin(baseTime * 2.0f);
}

glm::mat4 GetCenterTransform()
{
    glm::mat4 model = glm::translate(glm::mat4(1), tankPosition);
    model = glm::translate(model, glm::vec3(0, GetBaseHeight(), 0));
    return glm::rotate(model, glm::radians(centerAngle), glm::vec3(0, 1, 0));
}

glm::mat4 GetUpperTransform(int index)
{
    float side = index == 0 ? -1.0f : 1.0f;
    float angle = glm::radians(180.0f) * swapProgress;
    glm::vec3 position(side * 0.85f * std::cos(angle), 0.4f, side * 0.9f * std::sin(angle));
    // 중앙 몸체의 회전은 상부, 포신, 깃대에 함께 적용된다.
    return glm::translate(GetCenterTransform(), position);
}

glm::mat4 MakeBox(const glm::mat4& parent, glm::vec3 position, glm::vec3 size)
{
    return glm::scale(glm::translate(parent, position), size);
}

void GetPartTransforms(glm::mat4 parts[9])
{
    glm::mat4 root = glm::translate(glm::mat4(1), tankPosition);
    float height = GetBaseHeight();
    // 아래쪽 면은 항상 y=0이다. 높이가 바뀌면 중심도 높이의 절반만큼 올린다.
    parts[0] = MakeBox(root, glm::vec3(-0.95f, height / 2, 0), glm::vec3(0.75f, height, 2.6f));
    parts[1] = MakeBox(root, glm::vec3(0.95f, height / 2, 0), glm::vec3(0.85f, height, 2.4f));
    parts[2] = MakeBox(GetCenterTransform(), glm::vec3(0, 0.2f, 0), glm::vec3(3.0f, 0.4f, 2.2f));
    for (int i = 0; i < 2; i++)
    {
        float side = i == 0 ? 1.0f : -1.0f;
        float upperHeight = i == 0 ? 0.65f : 0.8f;
        float upperDepth = i == 0 ? 1.0f : 0.9f;
        glm::mat4 upper = GetUpperTransform(i);
        parts[3 + i] = MakeBox(upper, glm::vec3(0, upperHeight / 2, 0),
                              glm::vec3(i == 0 ? 1.0f : 0.9f, upperHeight, upperDepth));
        // 포신의 뿌리에서 먼저 회전하고, 포신 중심을 길이의 절반만큼 이동한다.
        glm::mat4 gun = glm::translate(upper, glm::vec3(0, upperHeight / 2, upperDepth / 2));
        gun = glm::rotate(gun, glm::radians(side * 55.0f * std::sin(gunTime * 1.5f)), glm::vec3(0, 1, 0));
        parts[5 + i] = MakeBox(gun, glm::vec3(0, 0, 0.65f), glm::vec3(0.14f, 0.14f, 1.3f));
        // 깃대도 상부 몸체 위의 뿌리를 중심으로 서로 반대로 기울인다.
        glm::mat4 pole = glm::translate(upper, glm::vec3(0, upperHeight, 0));
        pole = glm::rotate(pole, glm::radians(side * 40.0f * std::sin(poleTime * 1.5f)), glm::vec3(1, 0, 0));
        parts[7 + i] = MakeBox(pole, glm::vec3(0, 0.6f, 0), glm::vec3(0.1f, 1.2f, 0.1f));
    }
}


void KeyCallback(GLFWwindow* window, int key, int, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    bool stepKey = key == GLFW_KEY_LEFT || key == GLFW_KEY_RIGHT || key == GLFW_KEY_UP || key == GLFW_KEY_DOWN
        || key == GLFW_KEY_W || key == GLFW_KEY_A || key == GLFW_KEY_S || key == GLFW_KEY_D;
    if (action == GLFW_REPEAT && !stepKey) return;
    int direction = (mods & GLFW_MOD_SHIFT) ? -1 : 1;
    if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, true);
    else if (key == GLFW_KEY_M) lightOn = !lightOn;
    else if (key == GLFW_KEY_C) lightColorIndex = (lightColorIndex + 1) % 3;
    else if (key == GLFW_KEY_Y) lightOrbit = lightOrbit == direction ? 0 : direction;
    else if (key == GLFW_KEY_R) cameraOrbit = cameraOrbit == direction ? 0 : direction;
    // WASD는 카메라의 로컬 축이 아닌 월드 x/z축으로 이동한다.
    else if (key == GLFW_KEY_W) cameraPosition.z -= .3f;
    else if (key == GLFW_KEY_S) cameraPosition.z += .3f;
    else if (key == GLFW_KEY_A) cameraPosition.x -= .3f;
    else if (key == GLFW_KEY_D) cameraPosition.x += .3f;
    else if (key == GLFW_KEY_LEFT) tankPosition.x -= .2f;
    else if (key == GLFW_KEY_RIGHT) tankPosition.x += .2f;
    else if (key == GLFW_KEY_UP) tankPosition.z -= .2f;
    else if (key == GLFW_KEY_DOWN) tankPosition.z += .2f;
    // 19번의 d는 카메라 d와 겹치므로 아래 몸체 높이 애니메이션을 b로 옮긴다.
    else if (key == GLFW_KEY_B) animateBase = !animateBase;
    else if (key == GLFW_KEY_T) animateCenter = !animateCenter;
    else if (key == GLFW_KEY_G) animateGuns = !animateGuns;
    else if (key == GLFW_KEY_P) animatePoles = !animatePoles;
    else if (key == GLFW_KEY_L && !swapping)
    {
        swapStart = swapProgress;
        swapTarget = 1 - swapTarget;
        swapTime = 0;
        swapping = true;
    }
    else if (key == GLFW_KEY_I) ResetObjects();
    float limit = floorHalfSize - tankMargin;
    tankPosition.x = std::clamp(tankPosition.x, -limit, limit);
    tankPosition.z = std::clamp(tankPosition.z, -limit, limit);
    cameraPosition.x = std::clamp(cameraPosition.x, -30.0f, 30.0f);
    cameraPosition.z = std::clamp(cameraPosition.z, -30.0f, 30.0f);
}
void UpdateAnimation(float deltaTime)
{
    lightAngle = WrapAngle(lightAngle + lightOrbit * 40 * deltaTime);
    if (cameraOrbit)
    {
        glm::vec3 offset = cameraPosition - cameraTarget;
        cameraPosition = cameraTarget + glm::vec3(R(cameraOrbit * 25 * deltaTime) * glm::vec4(offset, 0));
    }
    if (animateBase) baseTime = std::fmod(baseTime + deltaTime, glm::radians(180.0f));
    if (animateCenter) centerAngle = WrapAngle(centerAngle + 45 * deltaTime);
    if (animateGuns) gunTime = std::fmod(gunTime + deltaTime, glm::radians(360.0f) / 1.5f);
    if (animatePoles) poleTime = std::fmod(poleTime + deltaTime, glm::radians(360.0f) / 1.5f);
    if (swapping)
    {
        swapTime += deltaTime;
        float progress = std::min(swapTime / 2, 1.0f);
        swapProgress = glm::mix(swapStart, swapTarget, progress);
        if (progress == 1) swapping = false;
    }
}
void DrawScene()
{
    BeginFrame();
    DrawMesh(cubeMesh, T({0,-.1f,0}) * S({floorHalfSize*2,.2f,floorHalfSize*2}), {.68f,.79f,.92f});
    glm::mat4 parts[9];
    GetPartTransforms(parts);
    for (int i = 0; i < 9; ++i) DrawMesh(cubeMesh, parts[i], partColors[i]);
    DrawLight();
}
void PrintControls()
{
    std::cout << "m: 조명 켜기/끄기, c: 조명 색 변경 (빨강/초록/파랑, 시작은 흰색)\n"
        << "y/Y: 조명 양/음 공전, r/R: 카메라 양/음 공전 (같은 방향 키로 정지)\n"
        << "w/a/s/d: 카메라 -z/-x/+z/+x 이동, 방향키: 탱크 이동\n"
        << "b: 아래 몸체 높이, t: 중앙 몸체 회전, g: 포신 회전, p: 깃대 회전, l: 상부 자리 교환\n"
        << "i: 초기화, q/Esc: 종료. 대문자는 Shift와 함께 누릅니다.\n";
}

int main()
{
    if (!glfwInit()) { std::cerr << "GLFW 초기화 실패\n"; return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(1000, 750, "1-28 Tank Lighting and Camera", nullptr, nullptr);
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

// 실습 29: 눈 내리는 행성 공전 장면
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
#include <array>
#include <random>
#include <stdexcept>
#include <vector>

struct Vertex { glm::vec3 position, normal; };
struct Mesh { GLuint vao = 0, vbo = 0; GLsizei count = 0; GLenum mode = GL_TRIANGLES; };
Mesh cubeMesh;
GLuint program = 0;
GLint modelLocation, viewProjectionLocation, normalLocation, colorLocation;
GLint lightPositionLocation, lightColorLocation, eyeLocation, lightIntensityLocation, unlitLocation;
int framebufferWidth = 1000, framebufferHeight = 750;
glm::vec3 cameraPosition, cameraTarget(0);
float cameraYaw = 20, cameraPitch = 32, cameraDistance = 22;
constexpr float MinCameraPitch = 12, MaxCameraPitch = 75;
constexpr float MinCameraDistance = 14, MaxCameraDistance = 36;
bool cameraDragging = false;
double previousCursorX = 0, previousCursorY = 0;
float lightAngle = 0, lightRadius = 0, lightHeight = 7;
float lightIntensity = 1;
bool lightOrbit = false;
constexpr float MinLightRadius = 2, MaxLightRadius = 11, MaxLightIntensity = 3;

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
uniform float lightIntensity;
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
    if (lightIntensity > 0.0) {
        vec3 offset = lightPosition - worldPosition;
        float distanceSquared = max(dot(offset, offset), 0.0001);
        vec3 L = offset * inversesqrt(distanceSquared);
        vec3 V = normalize(eyePosition - worldPosition);
        float diffuse = max(dot(N, L), 0.0);
        float specular = diffuse > 0.0 ? pow(max(dot(V, reflect(-L, N)), 0.0), 48.0) : 0.0;
        float attenuation = 1.0 / (1.0 + 0.012 * distanceSquared);
        color += lightIntensity * attenuation * lightColor * (0.95 * diffuse * objectColor + 0.45 * specular);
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
    lightIntensityLocation = glGetUniformLocation(program, "lightIntensity");
    unlitLocation = glGetUniformLocation(program, "unlit");
    UploadMesh(cubeMesh, MakeCubeVertices());
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}
void UpdateCameraPosition()
{
    float yaw = glm::radians(cameraYaw), pitch = glm::radians(cameraPitch);
    cameraPosition = cameraTarget + cameraDistance * glm::vec3(
        std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw));
}
void ResetCamera()
{
    // 장면 중심을 낮게 바라보고 고도를 올려 바닥과 세 궤도를 한눈에 구분한다.
    cameraTarget = {0, 1, 0};
    cameraYaw = 20;
    cameraPitch = 32;
    cameraDistance = 22;
    cameraDragging = false;
    UpdateCameraPosition();
}
void MouseButtonCallback(GLFWwindow* window, int button, int action, int)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT) return;
    cameraDragging = action == GLFW_PRESS;
    // 드래그를 새로 시작할 때 기준점을 잡아 첫 움직임에서 시점이 튀지 않게 한다.
    if (cameraDragging) glfwGetCursorPos(window, &previousCursorX, &previousCursorY);
}
void CursorPositionCallback(GLFWwindow*, double x, double y)
{
    if (cameraDragging)
    {
        // 마우스 이동량은 이미 입력 이벤트의 변위이므로 deltaTime을 곱하지 않는다.
        cameraYaw = WrapAngle(cameraYaw - static_cast<float>(x - previousCursorX) * .25f);
        cameraPitch = std::clamp(cameraPitch + static_cast<float>(y - previousCursorY) * .25f,
                                 MinCameraPitch, MaxCameraPitch);
        UpdateCameraPosition();
    }
    previousCursorX = x;
    previousCursorY = y;
}
void ScrollCallback(GLFWwindow*, double, double yOffset)
{
    // 거리 비율로 확대하여 가까운 시점에서도 휠 한 칸이 지나치게 크게 움직이지 않는다.
    cameraDistance = static_cast<float>(std::clamp(cameraDistance * std::exp(-.1 * yOffset),
        static_cast<double>(MinCameraDistance), static_cast<double>(MaxCameraDistance)));
    UpdateCameraPosition();
}
void WindowFocusCallback(GLFWwindow*, int focused)
{
    if (!focused) cameraDragging = false;
}
glm::mat4 GetViewTransform()
{
    glm::vec3 direction = glm::normalize(cameraTarget - cameraPosition);
    // 카메라가 중심 바로 위에 있어도 lookAt의 up과 시선이 평행해지지 않는다.
    glm::vec3 up = std::abs(direction.y) > 0.99f ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0);
    return glm::lookAt(cameraPosition, cameraTarget, up);
}
glm::mat4 GetProjectionTransform()
{
    float aspect = static_cast<float>(std::max(framebufferWidth, 1)) / std::max(framebufferHeight, 1);
    float halfAngle = std::tan(glm::radians(25.0f));
    // 세로로 좁은 창에서는 수평 시야를 보존해 행성과 광원이 잘리지 않게 한다.
    halfAngle *= std::max(1.0f, (4.0f / 3.0f) / aspect);
    return glm::perspective(2 * std::atan(halfAngle), aspect, .1f, 200.0f);
}
void BeginFrame()
{
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(program);
    glm::mat4 viewProjection = GetProjectionTransform() * GetViewTransform();
    glm::vec3 lightPosition = GetLightPosition(), lightColor(1.0f, .96f, .88f);
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, glm::value_ptr(viewProjection));
    glUniform3fv(lightPositionLocation, 1, glm::value_ptr(lightPosition));
    glUniform3fv(lightColorLocation, 1, glm::value_ptr(lightColor));
    glUniform3fv(eyeLocation, 1, glm::value_ptr(cameraPosition));
    glUniform1f(lightIntensityLocation, lightIntensity);
}
void DrawMesh(const Mesh& mesh, const glm::mat4& model, glm::vec3 color, int unlit = 0)
{
    // 비균일 확대를 하는 사각뿔도 법선이 올바른 방향을 유지하도록 역전치 행렬을 쓴다.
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
             glm::vec3(1.0f, .96f, .88f) * (.2f + .8f * std::min(lightIntensity, 1.0f)), 2);
}
void FramebufferSizeCallback(GLFWwindow*, int width, int height)
{
    framebufferWidth = width;
    framebufferHeight = height;
}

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
Mesh pyramidMesh, sphereMesh, orbitMesh;
constexpr float FloorHalfSize = 7, SnowTop = 9;
constexpr size_t SnowCount = 500;
struct Snowflake
{
    glm::vec3 position;
    float size, speed;
};
std::array<Snowflake, SnowCount> snowflakes;
bool snowStarted = false, snowFalling = false;

// 수성, 금성, 지구 순서. 크기뿐 아니라 궤도 반지름, 경사, 공전 속도도 다르게 둔다.
const float planetRadii[] = {.30f, .48f, .64f};
const float orbitRadii[] = {2.8f, 4.0f, 5.3f};
const float orbitTilts[] = {12, 28, -8};
const float orbitSpeeds[] = {42, 29, 19};
const float initialPlanetAngles[] = {35, 165, 280};
const glm::vec3 planetColors[] = {{.72f,.60f,.50f}, {.95f,.64f,.20f}, {.12f,.40f,.95f}};
float planetAngles[3]{};

glm::mat4 GetOrbitTransform(int index)
{
    // 궤도의 중심을 올려 기울어진 궤도에서도 행성이 바닥을 뚫지 않게 한다.
    return T({0, 2.7f, 0}) * R(orbitTilts[index], {1, 0, 0});
}
glm::vec3 GetPlanetPosition(int index)
{
    float angle = glm::radians(planetAngles[index]);
    glm::vec3 local(orbitRadii[index] * std::cos(angle), 0,
                    orbitRadii[index] * std::sin(angle));
    return glm::vec3(GetOrbitTransform(index) * glm::vec4(local, 1));
}
void InitScene()
{
    UploadMesh(pyramidMesh, MakePyramidVertices());
    UploadMesh(sphereMesh, MakeSphereVertices());
    std::vector<Vertex> circle;
    for (int i = 0; i < 160; ++i)
    {
        float angle = glm::radians(i * 360.0f / 160);
        circle.push_back({{std::cos(angle), 0, std::sin(angle)}, {0, 1, 0}});
    }
    UploadMesh(orbitMesh, circle, GL_LINE_LOOP);
}
void DeleteScene()
{
    DeleteMesh(pyramidMesh);
    DeleteMesh(sphereMesh);
    DeleteMesh(orbitMesh);
}
void ResetObjects()
{
    ResetCamera();
    // 처음에는 화면 오른쪽 위에 광원이 보인다. n/f는 높이를 유지하며 반지름을 바꾼다.
    lightRadius = std::sqrt(52.0f);
    lightAngle = glm::degrees(std::atan2(6.0f, 4.0f));
    lightHeight = 7;
    lightIntensity = 1;
    lightOrbit = false;
    snowStarted = snowFalling = false;
    for (int i = 0; i < 3; ++i) planetAngles[i] = initialPlanetAngles[i];

    // 재현 가능한 난수로 초기화한다. 각 눈송이는 서로 다른 낙하 속도를 유지한다.
    std::mt19937 random(29);
    std::uniform_real_distribution<float> horizontal(-FloorHalfSize + .1f, FloorHalfSize - .1f);
    std::uniform_real_distribution<float> height(.1f, SnowTop);
    std::uniform_real_distribution<float> size(.045f, .105f), speed(.8f, 2.5f);
    for (Snowflake& snow : snowflakes)
    {
        snow.position = {horizontal(random), height(random), horizontal(random)};
        snow.size = size(random);
        snow.speed = speed(random);
    }
}
void KeyCallback(GLFWwindow* window, int key, int, int action, int)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    bool stepKey = key == GLFW_KEY_N || key == GLFW_KEY_F || key == GLFW_KEY_EQUAL
        || key == GLFW_KEY_KP_ADD || key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT;
    if (action == GLFW_REPEAT && !stepKey) return;
    if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, true);
    else if (key == GLFW_KEY_S)
    {
        snowStarted = true;
        snowFalling = !snowFalling;
    }
    else if (key == GLFW_KEY_R) lightOrbit = !lightOrbit;
    else if (key == GLFW_KEY_N) lightRadius = std::max(MinLightRadius, lightRadius - .4f);
    else if (key == GLFW_KEY_F) lightRadius = std::min(MaxLightRadius, lightRadius + .4f);
    // 일반 키보드의 +/=(Shift 유무 모두 지원)와 숫자 키패드를 함께 처리한다.
    else if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_KP_ADD)
        lightIntensity = std::min(MaxLightIntensity, lightIntensity + .25f);
    else if (key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT)
        lightIntensity = std::max(0.0f, lightIntensity - .25f);
    else if (key == GLFW_KEY_C) ResetCamera();
    else if (key == GLFW_KEY_I) ResetObjects();
}
void UpdateAnimation(float deltaTime)
{
    for (int i = 0; i < 3; ++i)
        planetAngles[i] = WrapAngle(planetAngles[i] + orbitSpeeds[i] * deltaTime);
    if (lightOrbit) lightAngle = WrapAngle(lightAngle + 35 * deltaTime);
    if (!snowFalling) return;
    for (Snowflake& snow : snowflakes)
    {
        snow.position.y -= snow.speed * deltaTime;
        float ground = snow.size * .5f;
        if (snow.position.y <= ground)
        {
            // 육면체 밑면이 y=0에 닿으면 위로 되돌린다. 남은 이동 거리도 유지한다.
            snow.position.y = SnowTop - std::fmod(ground - snow.position.y, SnowTop - ground);
        }
    }
}
void DrawScene()
{
    BeginFrame();
    DrawMesh(cubeMesh, T({0, -.1f, 0}) * S({FloorHalfSize * 2, .2f, FloorHalfSize * 2}),
             {.52f, .57f, .63f});
    // 단위 사각뿔의 밑면 y=-.5를 y=0으로 옮기고, 높이를 2.4로 만든다.
    DrawMesh(pyramidMesh, T({0, 1, 0}) * S({2.4f, 2, 2.4f}), {.04f, .85f, .85f});
    for (int i = 0; i < 3; ++i)
    {
        DrawMesh(orbitMesh, GetOrbitTransform(i) * S(glm::vec3(orbitRadii[i])), planetColors[i] * .45f, 1);
        DrawMesh(sphereMesh, T(GetPlanetPosition(i)) * S(glm::vec3(planetRadii[i])), planetColors[i]);
    }
    if (snowStarted)
        for (const Snowflake& snow : snowflakes)
            DrawMesh(cubeMesh, T(snow.position) * S(glm::vec3(snow.size)), {.94f, .97f, 1});
    DrawLight();
}
void PrintControls()
{
    std::cout << "s: 눈 500개 낙하 시작/정지 (정지하면 현재 위치 유지)\n"
        << "r: 광원 y축 공전 시작/정지\n"
        << "n/f: 광원 가까이/멀리, +/-: 조명 세기 증가/감소 (0~3)\n"
        << "마우스 왼쪽 드래그: 시점 회전, 휠: 확대/축소, c: 카메라만 초기화\n"
        << "i: 초기화, q/Esc: 종료. 행성 3개는 항상 공전합니다.\n";
}

int main()
{
    if (!glfwInit()) { std::cerr << "GLFW 초기화 실패\n"; return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(1000, 750, "1-29 | Drag: orbit | Wheel: zoom | C: reset view", nullptr, nullptr);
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
        glfwSetMouseButtonCallback(window, MouseButtonCallback);
        glfwSetCursorPosCallback(window, CursorPositionCallback);
        glfwSetScrollCallback(window, ScrollCallback);
        glfwSetWindowFocusCallback(window, WindowFocusCallback);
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

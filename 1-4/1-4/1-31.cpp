// 실습 31: 배경 이미지와 반투명 텍스처 매핑
// 이 CPP만 빌드하고 textures/30-31 이미지 폴더를 함께 둔다. GLSL은 파일 안에 있다.
// 링크: opengl32.lib glew32.lib glfw3.lib / C++17 이상, x64.
// 읽는 순서: LoadImage -> MakeCubeVertices/MakePyramidVertices -> KeyCallback -> DrawScene.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <filesystem>
#pragma comment(lib,"windowscodecs.lib")
#pragma comment(lib,"ole32.lib")
#include <GL/glew.h>
#include <GL/glfw3.h>
#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>
#include <GL/glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Vertex { glm::vec3 position, normal; glm::vec2 uv; };
struct Face { GLint first; GLsizei count; int texture; };
struct Mesh { GLuint vao = 0, vbo = 0; std::vector<Face> faces; };
struct Image { int width, height; std::vector<unsigned char> pixels; };
Mesh cubeMesh, pyramidMesh;
std::array<GLuint, 6> faceTextures{};
std::array<glm::vec4, 6> faceTextureRects{};
GLuint program = 0;
GLint modelLocation, viewProjectionLocation, normalLocation, opacityLocation, unlitLocation, textureRectLocation;
int framebufferWidth = 1000, framebufferHeight = 750;
bool usePyramid = false;
float angleX = 24, angleY = -32;
int rotationX = 0, rotationY = 0;
constexpr float RotationSpeed = 45;
Mesh backgroundMesh;
GLuint backgroundTexture = 0;
float backgroundAspect = 1.5f;
bool transparent = false;
float transparentOpacity = .45f;
constexpr float MinOpacity = .3f, MaxOpacity = 1.0f;

glm::mat4 R(float degrees, glm::vec3 axis)
{
    return glm::rotate(glm::mat4(1), glm::radians(degrees), axis);
}
float WrapAngle(float angle)
{
    return std::fmod(std::fmod(angle, 360.0f) + 360.0f, 360.0f);
}
glm::mat4 GetModelTransform() { return R(angleX, {1,0,0}) * R(angleY, {0,1,0}); }
glm::mat4 GetViewTransform() { return glm::lookAt(glm::vec3(0,0,6), glm::vec3(0), glm::vec3(0,1,0)); }
glm::mat4 GetProjectionTransform()
{
    float aspect = static_cast<float>(std::max(framebufferWidth,1)) / std::max(framebufferHeight,1);
    // 세로로 좁은 창에서도 도형 전체가 보이도록 짧은 변에 맞춰 시야를 넓힌다.
    float halfAngle = std::tan(glm::radians(22.5f)) * std::max(1.0f, 1.0f/aspect);
    return glm::perspective(2*std::atan(halfAngle), aspect, .1f, 100.0f);
}

// JPEG/PNG를 Windows 기본 이미지 디코더(WIC)로 읽는다. 별도 이미지 라이브러리가 필요 없다.
void RequireResult(HRESULT result, const char* message)
{
    if (FAILED(result)) throw std::runtime_error(message);
}
struct ComSession
{
    bool initialized = false;
    ComSession()
    {
        HRESULT result = CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        initialized = SUCCEEDED(result);
        if (FAILED(result) && result != RPC_E_CHANGED_MODE)
            throw std::runtime_error("이미지 디코더 COM 초기화 실패");
    }
    ~ComSession() { if (initialized) CoUninitialize(); }
};
std::filesystem::path FindTextureDirectory()
{
    namespace fs = std::filesystem;
    wchar_t executable[32768]{};
    DWORD length = GetModuleFileNameW(nullptr,executable,32768);
    if (length == 0 || length >= 32768) throw std::runtime_error("실행 파일 경로 확인 실패");
    // 빌드된 실행 파일 옆의 복사본을 우선하고, 소스 폴더에서 직접 빌드한 경우도 지원한다.
    fs::path folder = fs::path(executable).parent_path();
    for (int i = 0; i < 8 && !folder.empty(); ++i)
    {
        fs::path candidate = folder/L"textures"/L"30-31";
        if (fs::is_regular_file(candidate/L"photo-01.jpg")) return candidate;
        fs::path parent = folder.parent_path();
        if (parent == folder) break;
        folder = parent;
    }
    fs::path candidate = fs::current_path()/L"textures"/L"30-31";
    if (fs::is_regular_file(candidate/L"photo-01.jpg")) return candidate;
    throw std::runtime_error("textures/30-31 폴더를 실행 파일 또는 소스 옆에 두세요.");
}
Image LoadImage(const std::filesystem::path& path)
{
    ComSession session;
    using Microsoft::WRL::ComPtr;
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    RequireResult(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
                  IID_PPV_ARGS(factory.GetAddressOf())),"WIC 생성 실패");
    RequireResult(factory->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,
                  WICDecodeMetadataCacheOnLoad,decoder.GetAddressOf()),"이미지 파일 열기 실패");
    RequireResult(decoder->GetFrame(0,frame.GetAddressOf()),"이미지 프레임 읽기 실패");
    RequireResult(factory->CreateFormatConverter(converter.GetAddressOf()),"RGBA 변환기 생성 실패");
    RequireResult(converter->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,
                  nullptr,0,WICBitmapPaletteTypeCustom),"이미지의 RGBA 변환 실패");
    UINT width = 0, height = 0;
    RequireResult(converter->GetSize(&width,&height),"이미지 크기 읽기 실패");
    if (width == 0 || height == 0 || width > 8192 || height > 8192)
        throw std::runtime_error("텍스처 이미지 크기가 지원 범위를 벗어납니다.");
    Image image{static_cast<int>(width),static_cast<int>(height),std::vector<unsigned char>(width*height*4)};
    std::vector<unsigned char> topDown(image.pixels.size());
    RequireResult(converter->CopyPixels(nullptr,width*4,static_cast<UINT>(topDown.size()),topDown.data()),
                  "이미지 픽셀 읽기 실패");
    // WIC 픽셀은 위에서 아래, OpenGL UV는 아래에서 위이므로 행 순서를 뒤집는다.
    for (UINT y = 0; y < height; ++y)
        std::copy_n(topDown.data()+y*width*4,width*4,image.pixels.data()+(height-1-y)*width*4);
    return image;
}
GLuint UploadTexture(const Image& image)
{
    GLuint texture = 0;
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_2D,texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT,1); // 행 끝의 추가 패딩 없이 RGBA 픽셀을 업로드한다.
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,image.width,image.height,0,GL_RGBA,GL_UNSIGNED_BYTE,image.pixels.data());
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glGenerateMipmap(GL_TEXTURE_2D);
    return texture;
}

void AddTriangle(std::vector<Vertex>& vertices, glm::vec3 a, glm::vec3 b, glm::vec3 c,
                 glm::vec2 uvA, glm::vec2 uvB, glm::vec2 uvC)
{
    glm::vec3 normal = glm::normalize(glm::cross(b-a,c-a));
    vertices.insert(vertices.end(),{{a,normal,uvA},{b,normal,uvB},{c,normal,uvC}});
}
void AddQuad(std::vector<Vertex>& vertices, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d)
{
    AddTriangle(vertices,a,b,c,{0,0},{1,0},{1,1});
    AddTriangle(vertices,a,c,d,{0,0},{1,1},{0,1});
}
std::vector<Vertex> MakeCubeVertices()
{
    const glm::vec3 p[] = {
        {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1},
        {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1}
    };
    const int faces[6][4] = {{0,1,2,3},{1,5,6,2},{5,4,7,6},{4,0,3,7},{3,2,6,7},{4,5,1,0}};
    std::vector<Vertex> vertices;
    for (const auto& face : faces) AddQuad(vertices,p[face[0]],p[face[1]],p[face[2]],p[face[3]]);
    return vertices;
}
std::vector<Vertex> MakePyramidVertices()
{
    const glm::vec3 corners[] = {{-1,-1,1},{1,-1,1},{1,-1,-1},{-1,-1,-1}};
    std::vector<Vertex> vertices;
    for (int face = 0; face < 4; ++face)
        AddTriangle(vertices,corners[face],corners[(face+1)%4],{0,1.2f,0},{0,0},{1,0},{.5f,1});
    AddQuad(vertices,corners[3],corners[2],corners[1],corners[0]);
    return vertices;
}
void UploadMesh(Mesh& mesh, const std::vector<Vertex>& vertices)
{
    glGenVertexArrays(1,&mesh.vao);
    glGenBuffers(1,&mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER,mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),nullptr);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex,normal)));
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex,uv)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
}
void DeleteMesh(Mesh& mesh)
{
    glDeleteBuffers(1,&mesh.vbo);
    glDeleteVertexArrays(1,&mesh.vao);
    mesh = Mesh{};
}
GLuint CompileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader,1,&source,nullptr);
    glCompileShader(shader);
    GLint success = GL_FALSE;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
    if (!success)
    {
        char log[2048]{};
        glGetShaderInfoLog(shader,sizeof(log),nullptr,log);
        std::cerr << log << '\n';
        glDeleteShader(shader);
        throw std::runtime_error("셰이더 컴파일 실패");
    }
    return shader;
}
void InitRenderer()
{
    const char* vertexSource = R"GLSL(#version 330 core
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec2 uv;
uniform mat4 model, viewProjection;
uniform mat3 normalMatrix;
uniform vec4 textureRect;
out vec2 texCoord;
out vec3 worldNormal;
void main() {
    texCoord = textureRect.xy + uv*textureRect.zw;
    worldNormal = normalMatrix*normal;
    gl_Position = viewProjection*model*vec4(position,1.0);
}
)GLSL";
    const char* fragmentSource = R"GLSL(#version 330 core
in vec2 texCoord;
in vec3 worldNormal;
uniform sampler2D faceImage;
uniform float opacity;
uniform bool unlit;
out vec4 fragmentColor;
void main() {
    vec4 texel = texture(faceImage,texCoord);
    // PNG의 투명 영역에는 도형 표면의 밝은 바탕색을 사용한다.
    vec3 color = mix(vec3(0.96,0.95,0.92),texel.rgb,texel.a);
    vec3 N = normalize(worldNormal);
    if (!gl_FrontFacing) N = -N;
    float shade = unlit ? 1.0 : 0.72 + 0.28*max(dot(N,normalize(vec3(1,2,3))),0.0);
    fragmentColor = vec4(color*shade,opacity);
}
)GLSL";
    GLuint vertex = CompileShader(GL_VERTEX_SHADER,vertexSource), fragment = 0;
    try { fragment = CompileShader(GL_FRAGMENT_SHADER,fragmentSource); }
    catch (...) { glDeleteShader(vertex); throw; }
    program = glCreateProgram();
    glAttachShader(program,vertex);
    glAttachShader(program,fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    GLint success = GL_FALSE;
    glGetProgramiv(program,GL_LINK_STATUS,&success);
    if (!success)
    {
        char log[2048]{};
        glGetProgramInfoLog(program,sizeof(log),nullptr,log);
        std::cerr << log << '\n';
        throw std::runtime_error("셰이더 연결 실패");
    }
    modelLocation = glGetUniformLocation(program,"model");
    viewProjectionLocation = glGetUniformLocation(program,"viewProjection");
    normalLocation = glGetUniformLocation(program,"normalMatrix");
    opacityLocation = glGetUniformLocation(program,"opacity");
    unlitLocation = glGetUniformLocation(program,"unlit");
    textureRectLocation = glGetUniformLocation(program,"textureRect");
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program,"faceImage"),0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}
void InitScene()
{
    std::filesystem::path textureDirectory = FindTextureDirectory();
    const wchar_t* files[] = {L"photo-01.jpg",L"photo-02.png",L"photo-03.png",L"photo-04.jpg",L"photo-05.jpg",L"photo-06.jpg"};
    // 원본의 위쪽부터 잰 세로 중심: 얼굴이 정사각 영역 안에 오도록 맞춘다.
    const float centerY[] = {.36f,.39f,.50f,.50f,.57f,.42f};
    for (int i = 0; i < 6; ++i)
    {
        Image image = LoadImage(textureDirectory/files[i]);
        faceTextures[i] = UploadTexture(image);
        // 원본 사진은 보존하고 UV로 정사각 영역을 선택해 비율을 유지한다.
        float side = static_cast<float>(std::min(image.width,image.height));
        float scaleX = side/image.width, scaleY = side/image.height;
        faceTextureRects[i] = glm::vec4((1-scaleX)/2,(1-scaleY)/2,scaleX,scaleY);
        float top = std::clamp(centerY[i]*image.height-side/2,0.0f,image.height-side);
        faceTextureRects[i].y = (image.height-top-side)/image.height;
    }
    UploadMesh(cubeMesh,MakeCubeVertices());
    for (int face = 0; face < 6; ++face) cubeMesh.faces.push_back({face*6,6,face});
    UploadMesh(pyramidMesh,MakePyramidVertices());
    for (int face = 0; face < 4; ++face) pyramidMesh.faces.push_back({face*3,3,face});
    pyramidMesh.faces.push_back({12,6,4});
    Image backgroundImage = LoadImage(textureDirectory/L"background.png");
    backgroundAspect = static_cast<float>(backgroundImage.width)/backgroundImage.height;
    backgroundTexture = UploadTexture(backgroundImage);
    std::vector<Vertex> background;
    AddQuad(background,{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0});
    UploadMesh(backgroundMesh,background);
}
void DeleteScene()
{
    DeleteMesh(cubeMesh);
    DeleteMesh(pyramidMesh);
    glDeleteTextures(static_cast<GLsizei>(faceTextures.size()),faceTextures.data());
    faceTextures.fill(0);
    DeleteMesh(backgroundMesh);
    glDeleteTextures(1,&backgroundTexture);
    backgroundTexture = 0;
}
void ResetObjects()
{
    usePyramid = false;
    angleX = 24;
    angleY = -32;
    rotationX = rotationY = 0;
    transparent = false;
    transparentOpacity = .45f;
}
void KeyCallback(GLFWwindow* window, int key, int, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    if (action == GLFW_REPEAT && key != GLFW_KEY_LEFT_BRACKET && key != GLFW_KEY_RIGHT_BRACKET) return;
    int direction = (mods & GLFW_MOD_SHIFT) ? -1 : 1;
    if (key == GLFW_KEY_C) usePyramid = false;
    else if (key == GLFW_KEY_P) usePyramid = true;
    // 소문자/대문자는 양/음 방향이다. 같은 방향 키를 다시 누르면 해당 축만 정지한다.
    else if (key == GLFW_KEY_X) rotationX = rotationX == direction ? 0 : direction;
    else if (key == GLFW_KEY_Y) rotationY = rotationY == direction ? 0 : direction;
    else if (key == GLFW_KEY_B) transparent = !transparent;
    else if (key == GLFW_KEY_LEFT_BRACKET) transparentOpacity = std::max(MinOpacity,transparentOpacity-.05f);
    else if (key == GLFW_KEY_RIGHT_BRACKET) transparentOpacity = std::min(MaxOpacity,transparentOpacity+.05f);
    else if (key == GLFW_KEY_S) ResetObjects();
    else if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window,true);
}
void UpdateAnimation(float deltaTime)
{
    angleX = WrapAngle(angleX + rotationX*RotationSpeed*deltaTime);
    angleY = WrapAngle(angleY + rotationY*RotationSpeed*deltaTime);
}
void FramebufferSizeCallback(GLFWwindow*, int width, int height)
{
    framebufferWidth = width;
    framebufferHeight = height;
}
void SetTransforms(const glm::mat4& model, const glm::mat4& viewProjection, bool unlit, float opacity)
{
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    glUniformMatrix4fv(modelLocation,1,GL_FALSE,glm::value_ptr(model));
    glUniformMatrix4fv(viewProjectionLocation,1,GL_FALSE,glm::value_ptr(viewProjection));
    glUniformMatrix3fv(normalLocation,1,GL_FALSE,glm::value_ptr(normalMatrix));
    glUniform4f(textureRectLocation,0,0,1,1);
    glUniform1f(opacityLocation,opacity);
    glUniform1i(unlitLocation,unlit);
}
void DrawFaces(const Mesh& mesh)
{
    glBindVertexArray(mesh.vao);
    for (const Face& face : mesh.faces)
    {
        // 면마다 사진과 해당 사진의 UV 영역을 함께 선택한다.
        glUniform4fv(textureRectLocation,1,glm::value_ptr(faceTextureRects[face.texture]));
        glBindTexture(GL_TEXTURE_2D,faceTextures[face.texture]);
        glDrawArrays(GL_TRIANGLES,face.first,face.count);
    }
}
void DrawBackground()
{
    // 배경은 직각투영 사각형에 그린다. 깊이를 쓰지 않아 앞의 도형을 가리지 않는다.
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_BLEND);
    float aspect = static_cast<float>(std::max(framebufferWidth,1))/std::max(framebufferHeight,1);
    glm::mat4 model = glm::scale(glm::mat4(1),glm::vec3(aspect,1,1));
    model[3].z = -.99f;
    SetTransforms(model,glm::ortho(-aspect,aspect,-1.0f,1.0f,-1.0f,1.0f),true,1);
    // 화면을 가득 채우되 배경 이미지의 비율을 유지한다(중앙 잘라내기).
    float scaleX = std::min(1.0f,aspect/backgroundAspect);
    float scaleY = std::min(1.0f,backgroundAspect/aspect);
    glUniform4f(textureRectLocation,(1-scaleX)/2,(1-scaleY)/2,scaleX,scaleY);
    glBindTexture(GL_TEXTURE_2D,backgroundTexture);
    glBindVertexArray(backgroundMesh.vao);
    glDrawArrays(GL_TRIANGLES,0,6);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}
void DrawScene()
{
    glViewport(0,0,framebufferWidth,framebufferHeight);
    glClearColor(.96f,.97f,.98f,1);
    glDepthMask(GL_TRUE);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glUseProgram(program);
    glActiveTexture(GL_TEXTURE0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    DrawBackground();
    SetTransforms(GetModelTransform(),GetProjectionTransform()*GetViewTransform(),false,
                  transparent ? transparentOpacity : 1.0f);
    const Mesh& mesh = usePyramid ? pyramidMesh : cubeMesh;
    if (transparent)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        // 두 도형은 볼록하므로 뒷면 다음 앞면 순서로 그리면 모든 시점에서 알파 합성이 맞는다.
        // 반투명 면이 깊이를 먼저 기록하면 뒤쪽 면이 사라지므로 깊이 기록은 잠시 끈다.
        glCullFace(GL_FRONT);
        DrawFaces(mesh);
        glCullFace(GL_BACK);
        DrawFaces(mesh);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
    else DrawFaces(mesh);
}
void PrintControls()
{
    std::cout << "c: 육면체, p: 사각뿔 (각 면에 서로 다른 사진을 사용합니다.)\n"
        << "x/X: x축 양/음 회전, y/Y: y축 양/음 회전. 대문자는 Shift와 함께 누릅니다.\n"
        << "같은 방향 키를 다시 누르면 그 축만 정지하며, 두 축을 동시에 회전할 수도 있습니다.\n"
        << "b: 반투명 켜기/끄기, [/]: 알파 감소/증가 (0.30~1.00, 기본 0.45)\n"
        << "s: 도형, 회전, 반투명 초기화, q/Esc: 종료\n";
}
int main()
{
    if (!glfwInit()) { std::cerr << "GLFW 초기화 실패\n"; return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS,24);
    GLFWwindow* window = glfwCreateWindow(1000,750,"1-31 | C/P: shape | X/Y: rotate | B: transparency | S: reset",nullptr,nullptr);
    if (!window) { std::cerr << "창 생성 실패\n"; glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW 초기화 실패\n";
        glfwDestroyWindow(window); glfwTerminate(); return 1;
    }
    while (glGetError() != GL_NO_ERROR) {}
    glfwSwapInterval(1);
    int result = 0;
    try
    {
        InitRenderer();
        InitScene();
        ResetObjects();
        glfwGetFramebufferSize(window,&framebufferWidth,&framebufferHeight);
        glfwSetFramebufferSizeCallback(window,FramebufferSizeCallback);
        glfwSetKeyCallback(window,KeyCallback);
        PrintControls();
        double previousTime = glfwGetTime();
        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            double now = glfwGetTime();
            float deltaTime = std::clamp(static_cast<float>(now-previousTime),0.0f,.1f);
            previousTime = now;
            if (framebufferWidth <= 0 || framebufferHeight <= 0) { glfwWaitEventsTimeout(.05); continue; }
            UpdateAnimation(deltaTime);
            DrawScene();
            glfwSwapBuffers(window);
        }
    }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; result = 1; }
    DeleteScene();
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}

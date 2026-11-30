// 실제 숨김 OpenGL 창에서 텍스처 로딩, UV, 도형, 회전, 배경과 알파 합성을 검사한다.
#include <fstream>
#include <string>
#define main ExerciseMain
#if ASSIGNMENT == 30
#include "../1-30.cpp"
#elif ASSIGNMENT == 31
#include "../1-31.cpp"
#else
#error ASSIGNMENT must be 30 or 31
#endif
#undef main

int checks = 0;
void Check(bool condition, const char* message)
{
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
bool Near(float a, float b, float tolerance = .001f) { return std::abs(a-b) < tolerance; }
void Press(GLFWwindow* window, int key, bool shift = false, int action = GLFW_PRESS)
{
    KeyCallback(window, key, 0, action, shift ? GLFW_MOD_SHIFT : 0);
}
bool Finite(const glm::mat4& matrix)
{
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
            if (!std::isfinite(matrix[c][r])) return false;
    return true;
}
std::vector<unsigned char> Frame(const char* name)
{
    DrawScene();
    std::vector<unsigned char> pixels(framebufferWidth * framebufferHeight * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, framebufferWidth, framebufferHeight, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    Check(glGetError() == GL_NO_ERROR, "OpenGL rendering error");
    std::ofstream image(std::string(name) + ".ppm", std::ios::binary);
    image << "P6\n" << framebufferWidth << ' ' << framebufferHeight << "\n255\n";
    for (int y = framebufferHeight-1; y >= 0; --y)
        image.write(reinterpret_cast<const char*>(pixels.data() + y * framebufferWidth * 3), framebufferWidth * 3);
    Check(image.good(), "Screenshot write failed");
    return pixels;
}
int DifferentPixels(const std::vector<unsigned char>& a, const std::vector<unsigned char>& b)
{
    int different = 0;
    for (size_t i = 0; i < a.size(); i += 3)
        if (std::abs(int(a[i])-int(b[i])) + std::abs(int(a[i+1])-int(b[i+1]))
            + std::abs(int(a[i+2])-int(b[i+2])) > 15) ++different;
    return different;
}
void CheckGeometry(const std::vector<Vertex>& vertices)
{
    bool normals = true, winding = true;
    for (const Vertex& v : vertices) normals &= Near(glm::length(v.normal), 1);
    for (size_t i = 0; i < vertices.size(); i += 3)
    {
        glm::vec3 a = vertices[i].position, b = vertices[i+1].position, c = vertices[i+2].position;
        glm::vec3 face = glm::cross(b-a, c-a);
        winding &= glm::length(face) > .00001f && glm::dot(face, vertices[i].normal) > 0;
    }
    Check(normals, "Normals must have unit length");
    Check(winding, "Triangles must be nondegenerate and face outward");
}
glm::ivec3 Pixel(const std::vector<unsigned char>& pixels, int x, int y)
{
    size_t i = (static_cast<size_t>(y)*framebufferWidth+x)*3;
    return {pixels[i],pixels[i+1],pixels[i+2]};
}
void CheckTextures()
{
    std::array<unsigned long long,6> hashes{};
    bool mipmaps = true, colorsVary = true, coordinates = true;
    for (int i = 0; i < 6; ++i)
    {
        glBindTexture(GL_TEXTURE_2D,faceTextures[i]);
        GLint width = 0, height = 0, mipWidth = 0;
        glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_WIDTH,&width);
        glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_HEIGHT,&height);
        glGetTexLevelParameteriv(GL_TEXTURE_2D,1,GL_TEXTURE_WIDTH,&mipWidth);
        Check(width>=512 && height>=512, "Every face must load a full-resolution art image");
        mipmaps &= mipWidth == std::max(width/2,1);
        std::vector<unsigned char> data(static_cast<size_t>(width)*height*3);
        glPixelStorei(GL_PACK_ALIGNMENT,1);
        glGetTexImage(GL_TEXTURE_2D,0,GL_RGB,GL_UNSIGNED_BYTE,data.data());
        unsigned long long hash = 1469598103934665603ull;
        for (unsigned char value : data) hash = (hash^value)*1099511628211ull;
        hashes[i] = hash;
        auto bounds = std::minmax_element(data.begin(),data.end());
        colorsVary &= int(*bounds.second)-int(*bounds.first)>50;
    }
    bool distinct = true;
    for (int i = 0; i < 6; ++i)
        for (int j = i+1; j < 6; ++j) distinct &= hashes[i]!=hashes[j];
    Check(distinct && colorsVary, "All six images must be distinct and contain image detail");
    Check(mipmaps, "Every texture must have generated mipmaps");
    for (const auto& vertices : {MakeCubeVertices(),MakePyramidVertices()})
        for (const Vertex& vertex : vertices)
            coordinates &= vertex.uv.x>=0 && vertex.uv.x<=1 && vertex.uv.y>=0 && vertex.uv.y<=1;
    Check(coordinates, "UV coordinates must remain within their image");
    Check(cubeMesh.faces.size()==6 && pyramidMesh.faces.size()==5, "Cube and pyramid must include every face and their bottom");
    bool uniqueFaces = true;
    for (const Mesh* mesh : {&cubeMesh,&pyramidMesh})
        for (size_t i = 0; i < mesh->faces.size(); ++i)
            for (size_t j = i+1; j < mesh->faces.size(); ++j)
                uniqueFaces &= mesh->faces[i].texture != mesh->faces[j].texture;
    Check(uniqueFaces, "Each shape face must use a different image");
    Check(glGetError()==GL_NO_ERROR,"Texture upload and readback must succeed");
    bool missingReported = false;
    try { LoadImage(FindTextureDirectory()/L"missing-texture-for-check.png"); }
    catch (const std::exception&) { missingReported = true; }
    Check(missingReported,"Missing images must report failure instead of silently rendering blank");
}
#if ASSIGNMENT == 31
void CheckTransparency(GLFWwindow* window, const std::vector<unsigned char>& initial)
{
    GLint width = 0;
    glBindTexture(GL_TEXTURE_2D,backgroundTexture);
    glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_WIDTH,&width);
    Check(width>=512,"Background must load the supplied photo at its original resolution");
    Check(Pixel(initial,10,10)!=Pixel(initial,10,framebufferHeight-11), "Background image must fill the screen");
    Press(window,GLFW_KEY_B);
    Check(transparent && Near(transparentOpacity,.45f),"b must enable semitransparency at the default alpha");
    auto translucent = Frame("cube-transparent");
    Check(DifferentPixels(initial,translucent)>10000,"Transparency must reveal the background and back faces");
    Check(Pixel(initial,10,10)==Pixel(translucent,10,10),"Transparency must not change the background outside the object");
    Press(window,GLFW_KEY_B,false,GLFW_REPEAT);
    Check(transparent,"Holding b must not toggle repeatedly");
    Press(window,GLFW_KEY_B);
    Check(DifferentPixels(initial,Frame("cube-opaque-again"))==0,"Disabling transparency must restore opaque rendering");
    Press(window,GLFW_KEY_B);
    for (int i = 0; i < 40; ++i) Press(window,GLFW_KEY_LEFT_BRACKET,false,GLFW_REPEAT);
    Check(Near(transparentOpacity,.3f),"Alpha must not go below 0.3");
    auto low = Frame("alpha-low");
    for (int i = 0; i < 40; ++i) Press(window,GLFW_KEY_RIGHT_BRACKET,false,GLFW_REPEAT);
    Check(Near(transparentOpacity,1),"Alpha must not exceed 1");
    auto high = Frame("alpha-high");
    Check(DifferentPixels(initial,high)==0,"Alpha one must render exactly like an opaque object");
    Check(DifferentPixels(low,high)>10000,"Changing alpha must affect the composited image");
    Press(window,GLFW_KEY_P); transparentOpacity = .45f;
    Frame("pyramid-transparent");
    GLboolean depthWrite = GL_FALSE;
    GLint culling = 0;
    glGetBooleanv(GL_DEPTH_WRITEMASK,&depthWrite);
    glGetIntegerv(GL_CULL_FACE_MODE,&culling);
    Check(depthWrite && glIsEnabled(GL_DEPTH_TEST) && !glIsEnabled(GL_BLEND) && culling==GL_BACK,
          "Transparent rendering must restore depth, blend and culling state");

    // 단색 앞면과 뒷면으로 합성 공식을 검사하여 이미지 내용과 무관하게 그리기 순서를 검증한다.
    ResetObjects(); angleX = angleY = 0;
    auto savedTextures = faceTextures;
    for (int i = 0; i < 6; ++i)
    {
        Image image{1,1,{0,0,0,255}};
        image.pixels[i==2 ? 2 : 0] = 255;
        faceTextures[i] = UploadTexture(image);
    }
    glUseProgram(program); glActiveTexture(GL_TEXTURE0);
    glViewport(0,0,framebufferWidth,framebufferHeight);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    DrawBackground();
    unsigned char background[3]{};
    glReadPixels(framebufferWidth/2,framebufferHeight/2,1,1,GL_RGB,GL_UNSIGNED_BYTE,background);
    transparent = true; transparentOpacity = .5f;
    auto sample = Frame("blend-order-check");
    glm::ivec3 actual = Pixel(sample,framebufferWidth/2,framebufferHeight/2);
    float shade = .72f+.28f*3/std::sqrt(14.0f);
    glm::vec3 expected = .5f*glm::vec3(255*shade,0,0) + .25f*glm::vec3(0,0,255*shade)
        + .25f*glm::vec3(background[0],background[1],background[2]);
    Check(glm::length(glm::vec3(actual)-expected)<4,"Blending must composite back face before front face with correct alpha");
    glDeleteTextures(6,faceTextures.data()); faceTextures = savedTextures;
    ResetObjects();
}
#endif
void CheckExercise(GLFWwindow* window)
{
    ResetObjects();
    CheckGeometry(MakeCubeVertices());
    CheckGeometry(MakePyramidVertices());
    CheckTextures();
    auto initial = Frame("cube");
    Check(!usePyramid && rotationX==0 && rotationY==0,"Initial cube must be stationary");
    Press(window,GLFW_KEY_P);
    Check(usePyramid,"p must select the pyramid");
    Check(DifferentPixels(initial,Frame("pyramid"))>20000,"Pyramid selection must change geometry visibly");
    Press(window,GLFW_KEY_C);
    Check(!usePyramid && DifferentPixels(initial,Frame("cube-again"))==0,"c must return to the cube with the same orientation");
    float x = angleX, y = angleY;
    Press(window,GLFW_KEY_X); UpdateAnimation(1);
    Check(Near(angleX,WrapAngle(x+45)) && Near(angleY,WrapAngle(y)),"x must rotate only around the x axis");
    Press(window,GLFW_KEY_X,false,GLFW_REPEAT);
    Check(rotationX==1,"Holding x must not toggle repeatedly");
    Press(window,GLFW_KEY_X); UpdateAnimation(1);
    Check(rotationX==0 && Near(angleX,WrapAngle(x+45)),"Same x key must stop x rotation");
    Press(window,GLFW_KEY_X,true); UpdateAnimation(1);
    Check(rotationX==-1 && Near(angleX,WrapAngle(x)),"Shift+x must reverse x rotation");
    Press(window,GLFW_KEY_S);
    Press(window,GLFW_KEY_Y); UpdateAnimation(1);
    Check(Near(angleY,WrapAngle(y+45)) && Near(angleX,x),"y must rotate only around the y axis");
    Press(window,GLFW_KEY_Y,true); UpdateAnimation(1);
    Check(rotationY==-1 && Near(angleY,WrapAngle(y)),"Shift+y must reverse y rotation");
    Press(window,GLFW_KEY_Y,true); UpdateAnimation(1);
    Check(rotationY==0 && Near(angleY,WrapAngle(y)),"Same reverse key must stop y rotation");
    Press(window,GLFW_KEY_X); Press(window,GLFW_KEY_Y); UpdateAnimation(2);
    Check(DifferentPixels(initial,Frame("rotated"))>10000,"Rotation must expose different textured faces");
    Press(window,GLFW_KEY_P);
    Check(rotationX==1 && rotationY==1,"Changing shape must preserve active rotations");

    ResetObjects(); Press(window,GLFW_KEY_X); Press(window,GLFW_KEY_Y,true);
    for (int i = 0; i < 60; ++i) UpdateAnimation(1.0f/30);
    glm::vec2 angle30(angleX,angleY);
    ResetObjects(); Press(window,GLFW_KEY_X); Press(window,GLFW_KEY_Y,true);
    for (int i = 0; i < 288; ++i) UpdateAnimation(1.0f/144);
    Check(glm::length(glm::vec2(angleX,angleY)-angle30)<.01f,"Rotation must be frame-rate independent");
    Press(window,GLFW_KEY_S);
    Check(!usePyramid && rotationX==0 && rotationY==0,"s must reset shape and stop both axes");
    Check(DifferentPixels(initial,Frame("reset"))==0,"Reset must restore the initial image");
#if ASSIGNMENT == 31
    CheckTransparency(window,initial);
#else
    glm::ivec3 corner = Pixel(initial,10,10);
    Check(glm::length(glm::vec3(corner)-glm::vec3(245,247,250))<2,"Exercise 30 must have a clean neutral background");
#endif
    bool visible = true;
    for (auto size : {glm::ivec2(480,640),glm::ivec2(1000,562)})
    {
        FramebufferSizeCallback(window,size.x,size.y);
        for (int a = 0; a < 360; a += 30)
        {
            angleX = static_cast<float>(a); angleY = static_cast<float>(a*2);
            glm::mat4 mvp = GetProjectionTransform()*GetViewTransform()*GetModelTransform();
            for (auto vertices : {MakeCubeVertices(),MakePyramidVertices()})
                for (auto vertex : vertices)
                {
                    glm::vec4 clip = mvp*glm::vec4(vertex.position,1);
                    visible &= clip.w>0 && std::abs(clip.x)<clip.w && std::abs(clip.y)<clip.w;
                }
        }
        ResetObjects();
        Frame(size.x<size.y ? "portrait" : "wide");
    }
    Check(visible,"Both shapes must stay in view during rotation at portrait and landscape sizes");
    FramebufferSizeCallback(window,0,0); DrawScene();
    Check(glGetError()==GL_NO_ERROR,"Minimization must not produce OpenGL errors");
    FramebufferSizeCallback(window,1000,750);
    ResetObjects();
    Check(DifferentPixels(initial,Frame("final-reset"))==0,"Resize and reset must preserve rendering state");
    Press(window,GLFW_KEY_Q); Check(glfwWindowShouldClose(window),"q must close the window");
    glfwSetWindowShouldClose(window,false);
    Press(window,GLFW_KEY_ESCAPE); Check(glfwWindowShouldClose(window),"Escape must close the window");
}
int main()
{
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE,GLFW_FALSE);
    glfwWindowHint(GLFW_DEPTH_BITS,24);
    GLFWwindow* window = glfwCreateWindow(1000,750,"Texture checks",nullptr,nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { glfwDestroyWindow(window); glfwTerminate(); return 1; }
    while (glGetError() != GL_NO_ERROR) {}
    int result = 0;
    try
    {
        InitRenderer(); InitScene();
        CheckExercise(window);
        std::cout << "PASS 1-" << ASSIGNMENT << ": " << checks << " checks\n";
    }
    catch (const std::exception& error) { std::cerr << "FAIL: " << error.what() << '\n'; result = 1; }
    DeleteScene(); glDeleteProgram(program);
    glfwDestroyWindow(window); glfwTerminate();
    return result;
}

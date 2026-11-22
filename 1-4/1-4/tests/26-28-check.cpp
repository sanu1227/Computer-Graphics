// 실제 숨김 OpenGL 컨텍스트에서 조명 결과와 PDF의 입력 동작을 검사한다.
#include <fstream>
#include <string>
#define main ExerciseMain
#if ASSIGNMENT == 26
#include "../1-26.cpp"
#elif ASSIGNMENT == 27
#include "../1-27.cpp"
#elif ASSIGNMENT == 28
#include "../1-28.cpp"
#else
#error ASSIGNMENT must be 26, 27, or 28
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
void CheckExercise(GLFWwindow* window)
{
    ResetObjects();
    CheckGeometry(MakeCubeVertices());
    auto initial = Frame("initial");
    int visible = 0;
    for (size_t i = 0; i < initial.size(); i += 3)
        if (initial[i] + initial[i+1] + initial[i+2] > 30) ++visible;
    Check(visible > 10000, "Initial scene must be visible");
#if ASSIGNMENT == 26
    CheckGeometry(MakePyramidVertices());
    Press(window, GLFW_KEY_N);
    auto pyramid = Frame("pyramid");
    Check(DifferentPixels(initial,pyramid) > 5000, "n must change the rendered shape");
    Press(window, GLFW_KEY_N, false, GLFW_REPEAT);
    Check(usePyramid, "Held toggle keys must not repeatedly change state");
    Press(window, GLFW_KEY_M);
    Check(DifferentPixels(pyramid,Frame("light-off")) > 5000, "m must remove direct lighting");
    ResetObjects();
    Press(window, GLFW_KEY_Y); UpdateAnimation(1);
    Check(Near(objectAngle,40), "y must rotate the object about y");
    Press(window, GLFW_KEY_Y); UpdateAnimation(1);
    Check(Near(objectAngle,40), "y again must stop rotation");
    ResetObjects();
    float angle = lightAngle;
    Press(window, GLFW_KEY_R); UpdateAnimation(1);
    Check(Near(lightAngle,angle+45), "r must orbit in the positive direction");
    Press(window, GLFW_KEY_R); UpdateAnimation(1);
    Check(Near(lightAngle,angle+45), "r again must stop orbit");
    Press(window, GLFW_KEY_R,true); UpdateAnimation(1);
    Check(Near(lightAngle,angle), "R must orbit in the negative direction");
    ResetObjects();
    lightAngle += 180;
    Check(DifferentPixels(initial,Frame("light-behind")) > 5000, "Orbit must change surface lighting");
    ResetObjects();
    for (bool shift : {false,true})
    {
        for (int i = 0; i < 100; ++i) Press(window,GLFW_KEY_Z,shift);
        Check(Near(lightRadius,shift ? MaxLightRadius : MinLightRadius), "z/Z radius must be bounded");
        glm::vec3 point(std::sin(glm::radians(lightAngle)),0,std::cos(glm::radians(lightAngle)));
        Check(glm::length(glm::vec3(GetOrbitTransform()*glm::vec4(point,1))-GetLightPosition()) < .001f,
              "Light marker must remain exactly on its resized orbit");
        Frame(shift ? "light-far" : "light-near");
    }
    ResetObjects(); Press(window,GLFW_KEY_Y); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 60; ++i) UpdateAnimation(1.0f/30);
    float angle30 = lightAngle, object30 = objectAngle;
    ResetObjects(); Press(window,GLFW_KEY_Y); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 288; ++i) UpdateAnimation(1.0f/144);
    Check(Near(lightAngle,angle30,.02f) && Near(objectAngle,object30,.02f), "Animation must be frame-rate independent");
#elif ASSIGNMENT == 27
    CheckGeometry(MakeSphereVertices());
    Check(glm::length(spherePositions[0]) == 0, "One sphere must be at the origin");
    for (int i = 0; i < 3; ++i)
        for (int j = i+1; j < 3; ++j)
            Check(glm::length(spherePositions[i]-spherePositions[j]) > sphereRadii[i]+sphereRadii[j],
                  "The three spheres must not overlap");
    auto previous = initial;
    const char* names[] = {"red-light","green-light","blue-light"};
    for (int i = 0; i < 3; ++i)
    {
        Press(window,GLFW_KEY_C);
        auto colored = Frame(names[i]);
        Check(DifferentPixels(previous,colored) > 5000, "c must change lighting on sphere surfaces");
        previous = colored;
    }
    Press(window,GLFW_KEY_C);
    Check(lightColorIndex == 0, "Light colors must cycle through three choices");
    Press(window,GLFW_KEY_C,false,GLFW_REPEAT);
    Check(lightColorIndex == 0, "Holding c must not skip colors");
    ResetObjects();
    float angle = lightAngle;
    Press(window,GLFW_KEY_R);
    Check(Near(lightAngle,angle+10), "r must rotate light positively");
    Press(window,GLFW_KEY_R,true);
    Check(Near(lightAngle,angle), "R must rotate light negatively");
    for (int i = 0; i < 18; ++i) Press(window,GLFW_KEY_R);
    Check(DifferentPixels(initial,Frame("light-behind")) > 5000, "Light orbit must move sphere highlights");
    Check(Near(glm::length(glm::vec2(GetLightPosition().x,GetLightPosition().z)),lightRadius),
          "Light orbit must keep its radius");
#else
    Press(window,GLFW_KEY_M);
    Check(DifferentPixels(initial,Frame("light-off")) > 10000, "m must remove lighting from tank and floor");
    ResetObjects();
    const char* names[] = {"red-light","green-light","blue-light"};
    auto previous = initial;
    for (int i = 0; i < 3; ++i)
    {
        Press(window,GLFW_KEY_C);
        auto colored = Frame(names[i]);
        Check(DifferentPixels(previous,colored) > 5000, "c must change tank and floor lighting");
        previous = colored;
    }
    Press(window,GLFW_KEY_C);
    Check(lightColorIndex == 0, "c must cycle exactly three light colors");
    ResetObjects();
    glm::vec3 camera = cameraPosition, light = GetLightPosition();
    Press(window,GLFW_KEY_Y); UpdateAnimation(1);
    Check(glm::length(GetLightPosition()-light)>1 && glm::length(cameraPosition-camera)<.001f,
          "y must orbit only the light");
    Check(DifferentPixels(initial,Frame("light-orbit")) > 5000, "Light orbit must visibly change shading");
    light = GetLightPosition();
    Press(window,GLFW_KEY_Y); UpdateAnimation(1);
    Check(glm::length(GetLightPosition()-light)<.001f, "y again must stop orbit");
    Press(window,GLFW_KEY_Y,true); UpdateAnimation(1);
    Check(Near(lightAngle,glm::degrees(std::atan2(5.0f,-3.0f))), "Y must reverse light orbit");
    ResetObjects();
    float radius = glm::length(cameraPosition-cameraTarget);
    Press(window,GLFW_KEY_R); UpdateAnimation(1);
    Check(glm::length(cameraPosition-camera)>1, "r must orbit the camera");
    Check(Near(glm::length(cameraPosition-cameraTarget),radius), "Camera orbit must preserve distance");
    Check(DifferentPixels(initial,Frame("camera-orbit"))>5000, "Camera orbit must visibly change viewpoint");
    glm::vec3 paused = cameraPosition;
    Press(window,GLFW_KEY_R); UpdateAnimation(1);
    Check(glm::length(cameraPosition-paused)<.001f, "r again must stop camera orbit");
    Press(window,GLFW_KEY_R,true); UpdateAnimation(1);
    Check(glm::length(cameraPosition-camera)<.001f, "R must reverse camera orbit");
    Press(window,GLFW_KEY_R,true,GLFW_REPEAT);
    Check(cameraOrbit == -1, "Holding an orbit key must not retoggle");
    ResetObjects();
    Press(window,GLFW_KEY_W); Check(Near(cameraPosition.z,camera.z-.3f), "w must move camera -z");
    Press(window,GLFW_KEY_S); Check(Near(cameraPosition.z,camera.z), "s must move camera +z");
    Press(window,GLFW_KEY_A); Check(Near(cameraPosition.x,camera.x-.3f), "a must move camera -x");
    Press(window,GLFW_KEY_D); Check(Near(cameraPosition.x,camera.x), "d must move camera +x");
    Check(!animateBase, "d must not trigger the old tank animation");
    for (int i = 0; i < 10; ++i) Press(window,GLFW_KEY_RIGHT);
    Check(tankPosition.x>1 && Near(tankPosition.y,0), "Arrows must move tank along the floor");
    Check(DifferentPixels(initial,Frame("tank-moved"))>1000, "Tank movement must be visible");
    for (int i = 0; i < 200; ++i) { Press(window,GLFW_KEY_RIGHT); Press(window,GLFW_KEY_UP); }
    Check(Near(tankPosition.x,floorHalfSize-tankMargin) && Near(tankPosition.z,-floorHalfSize+tankMargin),
          "Tank must stop at floor limits");
    Press(window,GLFW_KEY_B); Press(window,GLFW_KEY_T); Press(window,GLFW_KEY_G);
    Press(window,GLFW_KEY_P); Press(window,GLFW_KEY_L);
    bool contained = true, grounded = true;
    for (int frame = 0; frame < 360; ++frame)
    {
        UpdateAnimation(1.0f/60);
        glm::mat4 parts[9]; GetPartTransforms(parts);
        for (const auto& part : parts)
            for (const Vertex& vertex : MakeCubeVertices())
            {
                glm::vec3 point(part * glm::vec4(vertex.position,1));
                contained &= std::abs(point.x) <= floorHalfSize && std::abs(point.z) <= floorHalfSize;
            }
        grounded &= Near((parts[0]*glm::vec4(0,-.5f,0,1)).y,0) && Near((parts[1]*glm::vec4(0,-.5f,0,1)).y,0);
    }
    Check(contained, "Animated tank parts must stay on the floor at its boundary");
    Check(grounded, "Lower tank faces must stay grounded during height changes");
    Check(!swapping && Near(swapProgress,1), "Upper tank parts must finish swapping");
    cameraPosition = {0,7,0};
    Check(Finite(GetViewTransform()), "Camera directly above the target must have a valid view");
    Frame("camera-above");
    ResetObjects(); Press(window,GLFW_KEY_Y); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 60; ++i) UpdateAnimation(1.0f/30);
    glm::vec3 light30 = GetLightPosition(), camera30 = cameraPosition;
    ResetObjects(); Press(window,GLFW_KEY_Y); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 288; ++i) UpdateAnimation(1.0f/144);
    Check(glm::length(GetLightPosition()-light30)<.005f && glm::length(cameraPosition-camera30)<.005f,
          "Both orbits must be frame-rate independent");
#endif
    Press(window,GLFW_KEY_I);
    Check(lightOn && lightColorIndex == -1 && lightOrbit == 0, "i must restore initial lighting");
    Check(DifferentPixels(initial,Frame("reset")) == 0, "Reset must restore the initial image");
    FramebufferSizeCallback(window,0,0);
    DrawScene();
    Check(glGetError() == GL_NO_ERROR, "A minimized framebuffer must not cause an OpenGL error");
    FramebufferSizeCallback(window,640,480);
    Frame("resized");
    Press(window,GLFW_KEY_Q);
    Check(glfwWindowShouldClose(window), "q must close the window");
}
int main()
{
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE,GLFW_FALSE);
    glfwWindowHint(GLFW_DEPTH_BITS,24);
    GLFWwindow* window = glfwCreateWindow(1000,750,"Lighting checks",nullptr,nullptr);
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
    DeleteScene(); DeleteMesh(cubeMesh); glDeleteProgram(program);
    glfwDestroyWindow(window); glfwTerminate();
    return result;
}

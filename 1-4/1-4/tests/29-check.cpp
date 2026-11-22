// 실제 숨김 OpenGL 컨텍스트에서 조명 결과와 PDF의 입력 동작을 검사한다.
#include <fstream>
#include <string>
#define main ExerciseMain
#include "../1-29.cpp"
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
void CheckCamera(GLFWwindow* window)
{
    ResetObjects();
    glm::vec3 initialEye = cameraPosition;
    auto initial = Frame("camera-default");
    auto inside = [](glm::vec3 position) {
        glm::vec4 clip = GetProjectionTransform() * GetViewTransform() * glm::vec4(position,1);
        return clip.w > 0 && std::abs(clip.x) < clip.w*.98f && std::abs(clip.y) < clip.w*.98f;
    };
    bool framed = inside(GetLightPosition());
    for (float x : {-FloorHalfSize,FloorHalfSize})
        for (float z : {-FloorHalfSize,FloorHalfSize}) framed &= inside({x,0,z});
    for (int angle = 0; angle < 360; angle += 10)
        for (int i = 0; i < 3; ++i)
        {
            planetAngles[i] = static_cast<float>(angle);
            for (glm::vec3 axis : {glm::vec3(1,0,0),glm::vec3(0,1,0),glm::vec3(0,0,1)})
                for (float sign : {-1.0f,1.0f}) framed &= inside(GetPlanetPosition(i)+axis*planetRadii[i]*sign);
        }
    Check(framed, "Default camera must frame the full floor, light and all three complete orbits");
    ResetObjects();
    CursorPositionCallback(window,500,400);
    Check(cameraPosition == initialEye, "Moving the mouse without dragging must not change the view");
    MouseButtonCallback(window,GLFW_MOUSE_BUTTON_LEFT,GLFW_PRESS,0);
    double startX = previousCursorX, startY = previousCursorY;
    CursorPositionCallback(window,startX,startY);
    Check(glm::length(cameraPosition-initialEye)<.001f, "Starting a drag must not jump the camera");
    CursorPositionCallback(window,startX+120,startY+40);
    Check(glm::length(cameraPosition-initialEye)>1 && Near(glm::length(cameraPosition-cameraTarget),cameraDistance),
          "Dragging must orbit around a fixed target without changing distance");
    Check(DifferentPixels(initial,Frame("camera-drag"))>10000, "Dragging must visibly change the scene viewpoint");
    glm::vec3 dragEye = cameraPosition;
    MouseButtonCallback(window,GLFW_MOUSE_BUTTON_LEFT,GLFW_RELEASE,0);
    CursorPositionCallback(window,startX+240,startY+80);
    Check(cameraPosition == dragEye, "Releasing the mouse must stop orbiting");
    MouseButtonCallback(window,GLFW_MOUSE_BUTTON_LEFT,GLFW_PRESS,0);
    WindowFocusCallback(window,GLFW_FALSE);
    CursorPositionCallback(window,0,0);
    Check(!cameraDragging && cameraPosition==dragEye, "Losing focus must cancel a drag");

    ResetCamera();
    ScrollCallback(window,0,2);
    Check(cameraDistance<22, "Scrolling up must zoom in");
    Check(DifferentPixels(initial,Frame("camera-zoom"))>10000, "Zoom must change scene scale");
    ScrollCallback(window,0,-2);
    Check(glm::length(cameraPosition-initialEye)<.001f, "Opposite wheel input must restore the view");
    ScrollCallback(window,0,1000);
    Check(Near(cameraDistance,MinCameraDistance), "Zoom in must stop before entering the scene");
    ScrollCallback(window,0,-1000);
    Check(Near(cameraDistance,MaxCameraDistance), "Zoom out must have a usable upper bound");
    ResetCamera();
    MouseButtonCallback(window,GLFW_MOUSE_BUTTON_LEFT,GLFW_PRESS,0);
    CursorPositionCallback(window,previousCursorX,previousCursorY+10000);
    Check(Near(cameraPitch,MaxCameraPitch) && Finite(GetViewTransform()), "Upward orbit must not flip over the top");
    Frame("camera-high");
    CursorPositionCallback(window,previousCursorX,previousCursorY-20000);
    Check(Near(cameraPitch,MinCameraPitch) && cameraPosition.y>0 && Finite(GetViewTransform()),
          "Downward orbit must stay above the floor with a valid view");
    Frame("camera-low");

    glm::vec3 sampledEye[2];
    const int samples[] = {30,144};
    for (int run = 0; run < 2; ++run)
    {
        ResetCamera();
        MouseButtonCallback(window,GLFW_MOUSE_BUTTON_LEFT,GLFW_PRESS,0);
        startX = previousCursorX; startY = previousCursorY;
        for (int i = 1; i <= samples[run]; ++i)
            CursorPositionCallback(window,startX+120.0*i/samples[run],startY+40.0*i/samples[run]);
        sampledEye[run] = cameraPosition;
    }
    Check(glm::length(sampledEye[0]-sampledEye[1])<.001f, "Same drag distance must give the same view at different input rates");
    Press(window,GLFW_KEY_S); Press(window,GLFW_KEY_R); UpdateAnimation(.5f);
    glm::vec3 planet = GetPlanetPosition(0), light = GetLightPosition(), snow = snowflakes[0].position;
    Press(window,GLFW_KEY_C);
    Check(glm::length(cameraPosition-initialEye)<.001f && !cameraDragging, "c must reset only the camera and end dragging");
    Check(snowFalling && lightOrbit && GetPlanetPosition(0)==planet && GetLightPosition()==light
          && snowflakes[0].position==snow, "Camera reset must preserve snowfall, planets and lighting");
    ResetObjects();
    float horizontalProjection = GetProjectionTransform()[0][0];
    FramebufferSizeCallback(window,480,640);
    Check(Near(GetProjectionTransform()[0][0],horizontalProjection), "Portrait resize must preserve horizontal framing");
    Check(inside(GetLightPosition()), "Portrait view must retain the initial light");
    Frame("camera-portrait");
    FramebufferSizeCallback(window,1000,562); Frame("camera-wide");
    FramebufferSizeCallback(window,1000,750);
    Check(DifferentPixels(initial,Frame("camera-reset"))==0, "Reset and resize back must restore the default view");
}
void CheckExercise(GLFWwindow* window)
{
    ResetObjects();
    CheckGeometry(MakeCubeVertices());
    CheckGeometry(MakePyramidVertices());
    CheckGeometry(MakeSphereVertices());
    auto initial = Frame("initial");
    Check(!snowStarted && !snowFalling && !lightOrbit, "Snow and light orbit must start paused");
    glm::mat4 projection = glm::perspective(glm::radians(50.0f), 1000.0f/750, .1f, 200.0f);
    glm::vec4 lightClip = projection * GetViewTransform() * glm::vec4(GetLightPosition(), 1);
    Check(lightClip.w > 0 && lightClip.x > 0 && lightClip.x < lightClip.w
          && lightClip.y > 0 && lightClip.y < lightClip.w, "Light must initially appear in the upper right");
    Check(planetRadii[0] < planetRadii[1] && planetRadii[1] < planetRadii[2],
          "Mercury, Venus and Earth must have different sizes");
    bool safeOrbits = true;
    for (int angle = 0; angle < 360; ++angle)
        for (int i = 0; i < 3; ++i)
        {
            planetAngles[i] = static_cast<float>(angle);
            glm::vec3 p = GetPlanetPosition(i);
            safeOrbits &= p.y > planetRadii[i] && std::abs(p.x)+planetRadii[i] < FloorHalfSize
                && std::abs(p.z)+planetRadii[i] < FloorHalfSize;
            safeOrbits &= Near(glm::length(p-glm::vec3(0,2.7f,0)),orbitRadii[i]);
        }
    Check(safeOrbits, "All complete orbits must stay above and within the floor with fixed radii");
    ResetObjects();
    UpdateAnimation(1);
    Check(planetAngles[0] != initialPlanetAngles[0] && planetAngles[1] != initialPlanetAngles[1]
          && planetAngles[2] != initialPlanetAngles[2], "All three planets must orbit automatically");
    Check(DifferentPixels(initial, Frame("planets-moved")) > 500, "Planet orbits must change the image");

    ResetObjects();
    auto originalSnow = snowflakes;
    UpdateAnimation(.1f);
    Check(snowflakes[0].position == originalSnow[0].position, "Snow must not fall before s");
    ResetObjects();
    Press(window,GLFW_KEY_S);
    Check(snowStarted && snowFalling, "s must start snowfall");
    Press(window,GLFW_KEY_S,false,GLFW_REPEAT);
    Check(snowFalling, "Holding s must not toggle repeatedly");
    Check(DifferentPixels(initial,Frame("snow")) > 300, "Snow must be visible when enabled");
    bool validSnow = snowflakes.size() >= 300, variedSpeed = false, falling = true;
    UpdateAnimation(.01f);
    for (size_t i = 0; i < snowflakes.size(); ++i)
    {
        const auto& snow = snowflakes[i];
        validSnow &= snow.size > 0 && snow.size < .15f && snow.speed > 0
            && std::abs(snow.position.x)+snow.size/2 < FloorHalfSize
            && std::abs(snow.position.z)+snow.size/2 < FloorHalfSize;
        variedSpeed |= std::abs(snow.speed-snowflakes[0].speed) > .5f;
        falling &= Near(originalSnow[i].position.y-snow.position.y, snow.speed*.01f);
    }
    Check(validSnow && variedSpeed, "Hundreds of small snowflakes must have varied falling speeds");
    Check(falling, "Every snowflake must move downward at its own speed");
    Press(window,GLFW_KEY_S);
    auto pausedSnow = snowflakes;
    UpdateAnimation(1);
    bool paused = snowStarted && !snowFalling;
    for (size_t i = 0; i < snowflakes.size(); ++i) paused &= snowflakes[i].position == pausedSnow[i].position;
    Check(paused, "s again must freeze snow at its current position");
    Press(window,GLFW_KEY_S);
    Check(snowFalling, "s must resume paused snow");
    snowflakes[0].position.y = snowflakes[0].size/2 + .01f;
    snowflakes[0].speed = 2;
    UpdateAnimation(.1f);
    Check(Near(snowflakes[0].position.y,SnowTop-.19f), "Snow must recycle at ground contact and preserve overshoot");
    UpdateAnimation(1000);
    bool contained = true;
    for (const auto& snow : snowflakes)
        contained &= std::isfinite(snow.position.y) && snow.position.y >= snow.size/2 && snow.position.y <= SnowTop;
    Check(contained, "Repeated snow cycles must remain within vertical bounds");

    ResetObjects();
    glm::vec3 light = GetLightPosition();
    Press(window,GLFW_KEY_R); UpdateAnimation(1);
    Check(lightOrbit && glm::length(GetLightPosition()-light) > 1, "r must move the light around y");
    Check(Near(GetLightPosition().y,light.y)
          && Near(glm::length(glm::vec2(GetLightPosition().x,GetLightPosition().z)),lightRadius),
          "Light orbit must preserve height and radius");
    Press(window,GLFW_KEY_R,false,GLFW_REPEAT);
    Check(lightOrbit, "Holding r must not toggle repeatedly");
    Press(window,GLFW_KEY_R); light = GetLightPosition(); UpdateAnimation(1);
    Check(glm::length(GetLightPosition()-light) < .001f, "r again must stop the light");
    ResetObjects(); lightAngle += 180;
    Check(DifferentPixels(initial,Frame("light-behind")) > 10000, "Moving the light must change surface shading");

    ResetObjects(); float distance = glm::length(GetLightPosition());
    Press(window,GLFW_KEY_N);
    Check(glm::length(GetLightPosition()) < distance, "n must move the light closer to the center");
    Press(window,GLFW_KEY_F);
    Check(Near(glm::length(GetLightPosition()),distance), "f must move the light farther away");
    for (int i = 0; i < 100; ++i) Press(window,GLFW_KEY_N,false,GLFW_REPEAT);
    Check(Near(lightRadius,MinLightRadius), "Near distance must be bounded");
    auto nearLight = Frame("light-near");
    for (int i = 0; i < 100; ++i) Press(window,GLFW_KEY_F,false,GLFW_REPEAT);
    Check(Near(lightRadius,MaxLightRadius), "Far distance must be bounded");
    Check(DifferentPixels(nearLight,Frame("light-far")) > 10000, "Light distance must affect rendered lighting");

    ResetObjects();
    Press(window,GLFW_KEY_EQUAL,true);
    Check(Near(lightIntensity,1.25f), "Shift+= must increase intensity");
    Press(window,GLFW_KEY_KP_ADD);
    Check(Near(lightIntensity,1.5f), "Keypad + must increase intensity");
    Press(window,GLFW_KEY_MINUS); Press(window,GLFW_KEY_KP_SUBTRACT);
    Check(Near(lightIntensity,1), "Both minus keys must decrease intensity");
    for (int i = 0; i < 100; ++i) Press(window,GLFW_KEY_MINUS,false,GLFW_REPEAT);
    Check(Near(lightIntensity,0), "Intensity must never become negative");
    auto dim = Frame("light-zero");
    for (int i = 0; i < 100; ++i) Press(window,GLFW_KEY_EQUAL,true,GLFW_REPEAT);
    Check(Near(lightIntensity,MaxLightIntensity), "Intensity must have an upper bound");
    auto bright = Frame("light-bright");
    unsigned long long dimSum = 0, brightSum = 0;
    for (size_t i = 0; i < dim.size(); ++i) { dimSum += dim[i]; brightSum += bright[i]; }
    Check(brightSum > dimSum*2 && DifferentPixels(dim,bright) > 10000,
          "Increasing intensity must visibly brighten the surfaces");

    ResetObjects(); Press(window,GLFW_KEY_S); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 60; ++i) UpdateAnimation(1.0f/30);
    auto snow30 = snowflakes;
    glm::vec3 light30 = GetLightPosition(), planets30[3];
    for (int i = 0; i < 3; ++i) planets30[i] = GetPlanetPosition(i);
    ResetObjects(); Press(window,GLFW_KEY_S); Press(window,GLFW_KEY_R);
    for (int i = 0; i < 288; ++i) UpdateAnimation(1.0f/144);
    bool sameMotion = glm::length(GetLightPosition()-light30) < .005f;
    for (int i = 0; i < 3; ++i) sameMotion &= glm::length(GetPlanetPosition(i)-planets30[i]) < .005f;
    for (size_t i = 0; i < snowflakes.size(); ++i)
        sameMotion &= glm::length(snowflakes[i].position-snow30[i].position) < .005f;
    Check(sameMotion, "Snow, planets and light must be frame-rate independent");
    Frame("snow-and-orbits");
    Press(window,GLFW_KEY_I);
    Check(!snowStarted && !snowFalling && !lightOrbit && Near(lightIntensity,1), "i must reset animation and lighting");
    Check(DifferentPixels(initial,Frame("reset")) == 0, "Reset must restore the initial image");
    CheckCamera(window);
    FramebufferSizeCallback(window,0,0); DrawScene();
    Check(glGetError() == GL_NO_ERROR, "Minimized window must not cause OpenGL errors");
    FramebufferSizeCallback(window,640,480); Frame("resized");
    Press(window,GLFW_KEY_Q);
    Check(glfwWindowShouldClose(window), "q must close the window");
    glfwSetWindowShouldClose(window,false);
    Press(window,GLFW_KEY_ESCAPE);
    Check(glfwWindowShouldClose(window), "Escape must close the window");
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

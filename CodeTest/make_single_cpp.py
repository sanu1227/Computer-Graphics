"""시험에 가져갈 CPP 한 파일 생성. 기존 base/catalog는 변경하지 않는다."""
from pathlib import Path
import re
from textwrap import dedent

from feature_catalog import FEATURES, GROUPS, SLOTS

ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "ExamReference.cpp"


def clean(text):
    return dedent(text).strip()


def replace_once(source, before, after):
    assert source.count(before) == 1, before[:100]
    return source.replace(before, after, 1)


def function_span(source, name):
    match = re.search(r"^(?:void|bool|glm::mat4) " + name + r"\([^;]*?\)\s*\{", source, re.M)
    assert match, name
    start = source.index("{", match.start())
    depth, end = 1, start + 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return match.start(), end


def replace_function(source, name, code):
    start, end = function_span(source, name)
    return source[:start] + clean(code) + source[end:]


LIGHT_GLOBALS = clean("""
// 조명 설정: 변환 문제만 풀 때 lightingEnabled=false 그대로 사용합니다.
struct LitVertex { glm::vec3 position, normal; };
bool lightingEnabled = false; // true: 조명 계산 사용. false: 기존 고정색.
bool lightOn = true;          // 광원 켜기/끄기. 꺼도 환경광은 남습니다.
bool pointLight = true;       // true: 위치가 있는 점광원. false: 평행한 방향광.
bool twoSidedLighting = true; // 뒷면도 보이는 바닥/문에 양면 조명을 적용합니다.
bool unlitObject = false;     // 특정 물체를 광원 영향 없이 그릴 때 잠시 true.
glm::vec3 lightPosition(3, 5, 4), lightColor(1);
glm::vec3 lightDirection(-1, -1, -1); // 방향광의 빛이 진행하는 방향. 영벡터 금지.
glm::vec3 renderEye(6, 5, 9); // SetView가 현재 화면의 카메라 위치로 갱신합니다.
float ambientStrength = 0.2f, diffuseStrength = 0.8f, specularStrength = 0.35f;
float shininess = 32.0f; // 클수록 반짝이는 부분이 좁습니다. 1 이상 사용.
float lightAttenuation = 0.02f; // 점광원 거리 제곱 감쇠. 0이면 거리에 따른 감소 없음.
GLint modelLocation, normalLocation, lightingLocation, lightOnLocation;
GLint lightPositionLocation, lightColorLocation, lightDirectionLocation, eyeLocation;
GLint pointLightLocation, twoSidedLocation, materialLocation, attenuationLocation;
""")

DRAW_VERTICES = clean("""
// 정점/법선 업로드와 조명 공통 처리. 아래의 작업 영역만 수정해도 사용할 수 있습니다.
void DrawVertices(GLenum mode, const std::vector<LitVertex>& vertices,
                  glm::mat4 model, glm::vec3 color, bool surface)
{
    if (vertices.empty()) return;
    glUseProgram(program);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(LitVertex), vertices.data(), GL_STREAM_DRAW);
    glm::mat4 transform = viewProjection * model;
    glm::mat3 linear(model), normalMatrix(1);
    bool lit = lightingEnabled && !use2D && !unlitObject && surface;
    // 0 크기로 접히는 도형은 역행렬이 없으므로 그 순간 조명 계산을 생략합니다.
    lit = lit && std::abs(glm::determinant(linear)) > 1e-8f;
    if (lit) normalMatrix = glm::transpose(glm::inverse(linear));
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(normalLocation, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glUniform3fv(colorLocation, 1, glm::value_ptr(color));
    glUniform1i(lightingLocation, lit);
    glUniform1i(lightOnLocation, lightOn);
    glUniform1i(pointLightLocation, pointLight);
    glUniform1i(twoSidedLocation, twoSidedLighting);
    glUniform3fv(lightPositionLocation, 1, glm::value_ptr(lightPosition));
    glUniform3fv(lightDirectionLocation, 1, glm::value_ptr(lightDirection));
    glUniform3fv(lightColorLocation, 1, glm::value_ptr(lightColor));
    glUniform3fv(eyeLocation, 1, glm::value_ptr(renderEye));
    glUniform4f(materialLocation, ambientStrength, diffuseStrength, specularStrength, shininess);
    glUniform1f(attenuationLocation, lightAttenuation);
    glDrawArrays(mode, 0, static_cast<GLsizei>(vertices.size()));
}
void Primitive(GLenum mode, const std::vector<glm::vec3>& vertices, glm::mat4 model,
               glm::vec3 color)
{
    std::vector<LitVertex> data;
    for (auto p : vertices) data.push_back({p, {0, 1, 0}});
    auto faceNormal = [&](size_t a, size_t b, size_t c) {
        glm::vec3 n = glm::cross(vertices[b]-vertices[a], vertices[c]-vertices[a]);
        return glm::length(n)>1e-7f ? glm::normalize(n) : glm::vec3(0,1,0);
    };
    if (mode == GL_TRIANGLES)
        for (size_t i=0; i+2<data.size(); i+=3) {
            glm::vec3 n = faceNormal(i,i+1,i+2);
            data[i].normal=data[i+1].normal=data[i+2].normal=n;
        }
    if (mode == GL_TRIANGLE_FAN && data.size()>=3) {
        glm::vec3 n = faceNormal(0,1,2); // 하나의 평면인 부채꼴 면. 사각형/타일에 사용.
        for (auto& v : data) v.normal=n;
    }
    DrawVertices(mode, data, model, color, mode==GL_TRIANGLES || mode==GL_TRIANGLE_FAN);
}
""")

VERTEX_SHADER = clean('''
        const char *vs = R"GLSL(#version 330 core
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
uniform mat4 transform, model;
uniform mat3 normalMatrix;
out vec3 worldPosition, worldNormal;
void main(){
    worldPosition = vec3(model * vec4(position,1.0));
    worldNormal = normalMatrix * normal;
    gl_Position = transform * vec4(position,1.0);
}
)GLSL";
''')
FRAGMENT_SHADER = clean('''
        const char *fs = R"GLSL(#version 330 core
in vec3 worldPosition, worldNormal;
uniform vec3 color, lightPosition, lightDirection, lightColor, eyePosition;
uniform bool lightingEnabled, lightOn, pointLight, twoSidedLighting;
uniform vec4 material; // x=환경광, y=난반사, z=정반사, w=반짝임 지수
uniform float attenuation;
out vec4 outColor;
vec3 safeUnit(vec3 v){ return v * inversesqrt(max(dot(v,v),1e-12)); }
void main(){
    if(!lightingEnabled){ outColor=vec4(color,1.0); return; }
    vec3 N=safeUnit(worldNormal);
    if(twoSidedLighting && !gl_FrontFacing) N=-N;
    vec3 result=material.x * color;
    if(lightOn){
        vec3 offset=pointLight ? lightPosition-worldPosition : -lightDirection;
        vec3 L=safeUnit(offset);
        vec3 V=safeUnit(eyePosition-worldPosition);
        float diffuse=max(dot(N,L),0.0);
        float specular=diffuse>0.0 ? pow(max(dot(V,reflect(-L,N)),0.0),max(material.w,1.0)) : 0.0;
        float fade=pointLight ? 1.0/(1.0+max(attenuation,0.0)*dot(offset,offset)) : 1.0;
        result+=fade*lightColor*(material.y*diffuse*color+material.z*specular);
    }
    outColor=vec4(result,1.0);
}
)GLSL";
''')


def make_base():
    source = (ROOT / "base.cpp").read_text(encoding="utf-8-sig")
    source = source[source.index("#include"):]
    source = replace_once(source, "#include <cmath>", "#include <cmath>\n#include <cstddef>")
    source = replace_once(source, "void Require(", LIGHT_GLOBALS + "\n\nvoid Require(")
    source = replace_function(source, "Primitive", DRAW_VERTICES)
    source = replace_once(source, "color * (1.0f - 0.08f * f)",
                          "lightingEnabled && !unlitObject ? color : color * (1.0f - 0.08f * f)")
    # 원본 구 정점의 면 순서를 외향 법선과 일치시킵니다.
    source = replace_once(source, "result.insert(result.end(), {a, b, c});", "result.insert(result.end(), {a, c, b});")
    source = replace_once(source, "result.insert(result.end(), {a, c, d});", "result.insert(result.end(), {a, d, c});")
    source = replace_once(source, "Primitive(GL_TRIANGLES, points, model, color); // 원점 중심, 반지름 1.", clean("""
    // 구의 법선은 중심에서 표면으로 향합니다. 크기를 늘려도 역전치 행렬로 보정합니다.
    static const std::vector<LitVertex> smooth = [&] {
        std::vector<LitVertex> result;
        for (auto p : points) result.push_back({p, glm::normalize(p)});
        return result;
    }();
    DrawVertices(GL_TRIANGLES, smooth, model, color, true);
    """))
    source = replace_once(source, "void Ground()", clean("""
    // 광원 표시는 조명을 받지 않는 작은 구입니다. 실제 빛의 위치와 같은 값을 사용합니다.
    void DrawLightMarker(float radius=0.12f)
    {
        bool saved = unlitObject;
        unlitObject = true;
        Sphere(T(lightPosition)*S(glm::vec3(radius)), lightOn ? lightColor : glm::vec3(0.15f));
        unlitObject = saved;
    }
    """) + "\nvoid Ground()")
    source = replace_once(source, "float aspect = float(width) / height;", "renderEye = from; // 화면 분할에서도 현재 카메라로 반짝임을 계산합니다.\n    float aspect = float(width) / height;")
    source = replace_once(source, "// 여기에 blocks/*.inc의 namespace 전체를 붙인다.",
                          "// ===== 작업 전역 =====\n// 필요한 기능의 G 코드를 이 아래에 붙입니다. 변수와 보조 함수를 두는 곳입니다.")
    for name, text in {
        "OnReset": "시작/F5 초기화. R 코드를 붙입니다. 서로 다른 기능의 use2D 설정을 통일하세요.",
        "OnKey": "키 입력. K 코드를 붙입니다. key는 키 종류, action은 누름/반복/놓음, mods는 Shift 등입니다.",
        "OnMouse": "클릭/놓기. M 코드를 붙입니다. button은 버튼 종류, action은 상태입니다.",
        "OnCursor": "마우스 이동. C 코드를 붙입니다. 현재 좌표는 mouseX, mouseY입니다.",
        "OnUpdate": "시간 갱신. U 코드를 붙입니다. dt는 이전 프레임 이후 지난 초입니다.",
        "OnDraw": "그리기. D 코드를 붙입니다. 아래 기본 노란 상자 한 줄은 새 그리기로 교체합니다.",
    }.items():
        source = replace_once(source, "void " + name + "(", "// ===== 작업 " + name + " =====\n// " + text + "\nvoid " + name + "(")
    source = replace_once(source, "15번 Camera가 이 값을 바꾼다.", "P02~P04 기능에서 이 값을 바꿉니다.")
    for name, shader in [("vs", VERTEX_SHADER), ("fs", FRAGMENT_SHADER)]:
        source, count = re.subn(r'const char \*' + name + r' = R"GLSL\(.*?\)GLSL";', lambda _: shader, source, count=1, flags=re.S)
        assert count == 1
    uniforms = {
        "modelLocation": "model", "normalLocation": "normalMatrix",
        "lightingLocation": "lightingEnabled", "lightOnLocation": "lightOn",
        "pointLightLocation": "pointLight", "twoSidedLocation": "twoSidedLighting",
        "lightPositionLocation": "lightPosition", "lightColorLocation": "lightColor",
        "lightDirectionLocation": "lightDirection", "eyeLocation": "eyePosition",
        "materialLocation": "material", "attenuationLocation": "attenuation",
    }
    source = replace_once(source, "        glGenVertexArrays(1, &vao);", "\n".join(
        f'        {variable} = glGetUniformLocation(program, "{name}");' for variable, name in uniforms.items()
    ) + "\n        glGenVertexArrays(1, &vao);")
    source = replace_once(source, "glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);", clean("""
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(LitVertex),
                              reinterpret_cast<void*>(offsetof(LitVertex, position)));
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(LitVertex),
                              reinterpret_cast<void*>(offsetof(LitVertex, normal)));
        glEnableVertexAttribArray(1);
    """))
    source = source.replace('"OpenGL Exam Kit"', '"OpenGL Single CPP Reference"')
    return source.rstrip()


def extra(id, title, blocks, use, change, caution, arguments=(), related=()):
    return dict(id=id, title=title, mode="3D", keywords=title, blocks={s: clean(c) for s,c in blocks.items()},
                use=use, change=change, caution=caution, arguments=arguments, related=related)


PENDULUM_MOTION = clean("""
struct PendulumMotion {
    bool running=false;
    float seconds=0;

    void SetRunning(bool start)
    {
        running=start;
        if(!running) seconds=0; // 정지하면 각도도 0도로 복귀합니다.
    }
    void Update(float dt)
    {
        if(running) seconds+=dt;
    }
    float Angle(float amplitude, float angularSpeed) const
    {
        return amplitude*std::sin(angularSpeed*seconds);
    }
};
""")


EXTRAS = [
    extra("A09", "두 부품 독립 왕복·시작·정지하면 원위치", {
        "G": PENDULUM_MOTION + "\n\nPendulumMotion leftMotion, rightMotion;",
        "R": """
        use2D=false;
        leftMotion=PendulumMotion{};
        rightMotion=PendulumMotion{};
        """, "K": """
        if(action==GLFW_PRESS) {
            if(key==GLFW_KEY_1) leftMotion.SetRunning(true);
            if(key==GLFW_KEY_2) leftMotion.SetRunning(false);
            if(key==GLFW_KEY_3) rightMotion.SetRunning(true);
            if(key==GLFW_KEY_4) rightMotion.SetRunning(false);
        }
        """, "U": """
        leftMotion.Update(dt);
        rightMotion.Update(dt);
        """, "D": """
        const float hingeY=2.2f, length=1.0f;
        glm::mat4 left=T({-1.4f,hingeY,0})*R(leftMotion.Angle(60.0f,2.6f),{1,0,0});
        glm::mat4 right=T({1.4f,hingeY,0})*R(rightMotion.Angle(60.0f,2.6f),{1,0,0});
        Box(T({0,hingeY+0.1f,0})*S({3,0.2f,0.5f}),Blue);
        Box(left*T({0,-length/2,0})*S({0.2f,length,0.2f}),Red);
        Box(right*T({0,-length/2,0})*S({0.2f,length,0.2f}),Green);
        """},
        "1/2는 왼쪽, 3/4는 오른쪽 부품의 시작/정지입니다. 부품마다 시간과 실행 상태를 따로 둡니다.",
        "60은 한쪽 최대각(도), 2.6은 사인 함수의 각속도(라디안/초)입니다. hingeY는 부품 윗끝 높이, length는 부품 전체 길이입니다.",
        "기존 코드에 연결할 때는 예제 D 대신 각 부품의 기존 모델에 Angle 결과를 사용합니다. X02에는 PendulumMotion이 포함되어 있습니다. 함께 사용할 때 구조체 정의는 전역에 한 번만 둡니다.",
        [("motion.SetRunning(start)", [("start", "true면 진행, false면 시간을 0초로 돌려 원래 각도로 복귀합니다.")]),
         ("motion.Update(dt)", [("dt", "지난 프레임에서 흐른 시간(초)입니다. 실행 중일 때만 누적됩니다.")]),
         ("motion.Angle(amplitude, angularSpeed)", [("amplitude", "왕복하는 한쪽 최대각(도)입니다."), ("angularSpeed", "사인 함수의 각속도(라디안/초)입니다. 2.6이면 한 주기는 약 2.42초입니다.")])],
        ("A02","T05","X02")),
    extra("L01", "선택 조명 켜기·끄기·위치·색", {
        "R": """
        use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
        lightPosition={3,5,4}; lightColor={1,1,1};
        ambientStrength=0.2f; diffuseStrength=0.8f; specularStrength=0.35f; shininess=32;
        lightAttenuation=0.02f;
        """, "K": "if(key==GLFW_KEY_L && action==GLFW_PRESS) lightOn=!lightOn;",
        "D": """
        Box(T({-1,0.5f,0}),Yellow);
        Sphere(T({1,0.7f,0})*S({0.7f,0.7f,0.7f}),Blue);
        DrawLightMarker();
        """}, "기존 Box/Sphere/Primitive에 환경광·난반사·정반사를 적용합니다. 셰이더는 이미 이 파일에 포함되어 있습니다.",
        "lightPosition={x,y,z}는 월드 좌표. lightColor={r,g,b}는 각 0~1. L은 광원만 꺼서 약한 환경광을 남깁니다. lightingEnabled=false면 조명 기능 전체를 끄고 고정색으로 그립니다.",
        "기본 상태는 lightingEnabled=false입니다. 조명 문제에서만 R 코드를 복사하세요. 2D, 점, 선은 고정색으로 표시합니다. 그림자는 생성하지 않습니다.",
        [("DrawLightMarker(radius=0.12f)", [("radius", "광원 위치를 나타내는 구의 반지름입니다. 조명 범위나 밝기에는 영향을 주지 않습니다.")])]),
    extra("L02", "광원 공전·반지름·높이·시작·정지", {
        "G": """
        float lampAngle=0, lampSpeed=45, lampRadius=4, lampHeight=3;
        bool lampMoving=false;
        glm::vec3 lampCenter(0);
        """, "R": """
        use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
        lampAngle=0; lampMoving=false;
        lightPosition=lampCenter+glm::vec3(lampRadius,lampHeight,0);
        """, "K": """
        if(action==GLFW_PRESS) {
            if(key==GLFW_KEY_P) lampMoving=true;
            if(key==GLFW_KEY_S) lampMoving=false;
        }
        """, "U": """
        if(lampMoving) lampAngle+=lampSpeed*dt;
        lightPosition=glm::vec3(T(lampCenter)*R(lampAngle,{0,1,0})
                               *glm::vec4(lampRadius,lampHeight,0,1));
        """, "D": """
        Ground();
        Box(T({-1,0.5f,0}),Yellow);
        Sphere(T({1,0.7f,0})*S({0.7f,0.7f,0.7f}),Blue);
        DrawLightMarker();
        """}, "공전 행렬로 실제 광원 위치를 갱신합니다. P 시작, S 정지입니다.",
        "lampRadius=공전 반지름, lampHeight=중심 기준 높이, lampCenter=공전 중심, lampSpeed=초당 회전각(음수는 반대 방향).",
        "광원 표시만 돌리지 말고 lightPosition을 바꿉니다. 방과 함께 이동할 광원은 동일한 room 행렬을 위치 계산 맨 앞에 곱합니다. direction은 w=0, 위치는 w=1입니다."),
    extra("L03", "점광원·방향광 선택", {
        "R": """
        use2D=false; lightingEnabled=true; lightOn=true;
        pointLight=true; lightPosition={3,5,4}; lightDirection={-1,-1,-1};
        """, "K": """
        if(action==GLFW_PRESS) {
            if(key==GLFW_KEY_1) pointLight=true;
            if(key==GLFW_KEY_2) pointLight=false;
        }
        """, "D": """
        Ground();
        Box(T({0,0.5f,0})*R(25,{0,1,0}),Yellow);
        if(pointLight) DrawLightMarker();
        """}, "1은 위치와 거리 감쇠가 있는 점광원, 2는 모든 위치에 같은 방향으로 비추는 방향광입니다.",
        "lightDirection은 빛의 진행 방향입니다. {0,-1,0}은 위에서 아래로 비춥니다. 물체에서 광원으로 향하는 L은 셰이더에서 -lightDirection으로 계산합니다.",
        "방향광에서는 lightPosition과 lightAttenuation이 적용되지 않습니다. lightDirection={0,0,0}을 사용하지 않습니다."),
    extra("L04", "재질·환경광·난반사·정반사·반짝임", {
        "R": """
        use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
        lightPosition={3,5,4}; lightColor={1,1,1};
        ambientStrength=0.2f; diffuseStrength=0.8f; specularStrength=0.7f;
        shininess=64; lightAttenuation=0.02f;
        """, "D": """
        float savedSpecular=specularStrength, savedShininess=shininess;
        specularStrength=0; // 왼쪽: 반짝임 없는 표면
        Sphere(T({-1,1,0}),Blue);
        specularStrength=0.8f; shininess=64; // 오른쪽: 좁고 밝은 반짝임
        Sphere(T({1,1,0}),Blue);
        specularStrength=savedSpecular; shininess=savedShininess; // 다음 물체를 위해 복원
        DrawLightMarker();
        """}, "같은 모양에서도 재질 값으로 표면의 밝기와 반짝임을 바꿉니다.",
        "ambientStrength=어두운 면의 기본 밝기, diffuseStrength=빛을 향하는 면의 밝기, specularStrength=반짝임 세기(0이면 없음), shininess=반짝임 지수(클수록 좁음, 1 이상). lightAttenuation=거리 제곱 감쇠(0 이상).",
        "값은 그리기 호출 직전에 설정합니다. 한 물체만 바꾼 뒤 원래 값을 복원하세요. 비균일 확대에는 transpose(inverse(mat3(model)))로 법선을 보정합니다. 크기 0인 순간은 조명을 생략합니다."),
    extra("X01", "시소 판·손잡이 함께 기울이기와 전체 회전", {
        "G": "float seesawAngle=0, assemblyAngle=0;",
        "R": "use2D=false; seesawAngle=0; assemblyAngle=0;",
        "K": """
        if(action==GLFW_PRESS || action==GLFW_REPEAT) {
            if(key==GLFW_KEY_A) seesawAngle=std::clamp(seesawAngle+5.0f,-30.0f,30.0f);
            if(key==GLFW_KEY_D) seesawAngle=std::clamp(seesawAngle-5.0f,-30.0f,30.0f);
            if(key==GLFW_KEY_Y) assemblyAngle+=(mods&GLFW_MOD_SHIFT) ? -5.0f : 5.0f;
        }
        """, "D": """
        Ground();
        glm::mat4 whole=R(assemblyAngle,{0,1,0});
        glm::vec3 pivot(0,1.4f,0); // 판 중심에 있는 회전축
        glm::mat4 tilt=T(pivot)*R(seesawAngle,{0,0,1})*T(-pivot);
        Box(whole*T({0,0.7f,0})*S({0.4f,1.4f,0.8f}),Green); // 받침대
        Box(whole*tilt*T({0,1.4f,0})*S({4,0.2f,0.8f}),Yellow); // 판
        for(float x : {-1.2f,1.2f}) {
            Box(whole*tilt*T({x,1.8f,0})*S({0.1f,0.6f,0.1f}),Blue); // 손잡이 기둥
            Box(whole*tilt*T({x,2.1f,0})*S({0.1f,0.1f,0.6f}),Red); // 손잡이 가로봉
        }
        """}, "A/D로 판과 손잡이만 기울이고, Y/Shift+Y로 받침대까지 함께 회전합니다.",
        "seesawAngle=판 기울기, assemblyAngle=전체 Y축 각도, pivot=판의 회전 중심. S의 세 값은 전체 가로·높이·깊이입니다.",
        "고정 바닥에는 whole/tilt를 붙이지 않습니다. 받침대에는 whole만, 판·손잡이에는 whole*tilt를 한 번씩 붙입니다. 자동 왕복은 A02의 waveAngle을 seesawAngle 대신 사용합니다."),
    extra("X02", "팔 끝 위치 따라가기·손 수평 유지·선택 이동", {
        "G": PENDULUM_MOTION + "\n\n" + clean("""
        const float craneBaseHeight=0.2f;
        const float cranePivotY=2.3f;   // 위 몸체 중심의 회전축 높이
        const float craneBeamHeight=0.2f;
        const float craneArmLength=1.0f;
        const float craneOuterX=1.4f;   // 0단계에서 중심과 팔 사이 거리
        const float craneStepX=0.12f;   // 한 단계 안쪽으로 이동하는 거리
        struct CraneArm {
            int inward=0;              // 0=가장 바깥, 5=다섯 칸 안쪽
            PendulumMotion motion;
        };
        CraneArm craneArms[2];
        int craneSelected=0;           // 0=왼쪽, 1=오른쪽
        float craneYaw=0, craneSpread=0;
        bool craneCameraOrbit=false;
        bool craneToggleRotation=false; // true: 5/6을 한 번 눌러 시작하고 같은 키로 정지
        int craneYawCommand=0;         // 토글 모드의 회전 방향: -1, 0, 1

        glm::mat4 CraneBeam()
        {
            float roll=3.0f*(craneArms[1].inward-craneArms[0].inward);
            return R(craneYaw,{0,1,0})*T({0,cranePivotY,0})*R(roll,{0,0,1});
        }
        glm::mat4 CraneArmFrame(int index)
        {
            const auto& arm=craneArms[index];
            float side=index==0 ? -1.0f : 1.0f;
            float x=side*(craneOuterX-craneStepX*arm.inward);
            // 위 몸체 아랫면에 붙은 점을 월드 위치로 바꿉니다.
            glm::vec3 anchor(CraneBeam()*glm::vec4(x,-craneBeamHeight/2,0,1));
            float swing=arm.motion.Angle(60.0f,2.6f);
            return T(anchor)*R(craneYaw,{0,1,0})*R(side*craneSpread,{0,0,1})*R(swing,{1,0,0});
        }
        glm::mat4 CraneHandFrame(glm::mat4 armFrame)
        {
            // 팔 행렬에서 끝점 위치만 계산하고, 손의 방향에는 Y축 회전만 적용합니다.
            glm::vec3 handPosition(armFrame*glm::vec4(0,-craneArmLength,0,1));
            return T(handPosition)*R(craneYaw,{0,1,0});
        }
        void UpdateCraneMotion(float dt, int heldDirection)
        {
            int direction=craneToggleRotation ? craneYawCommand : heldDirection;
            craneYaw+=55.0f*direction*dt;
            float spreadTarget=heldDirection==0 ? 0.0f : 20.0f;
            float maxStep=100.0f*dt;
            craneSpread+=std::clamp(spreadTarget-craneSpread,-maxStep,maxStep);
            for(auto& arm : craneArms)
                arm.motion.Update(dt);
        }
        """), "R": """
        use2D=false;
        craneArms[0]=CraneArm{};
        craneArms[1]=CraneArm{};
        craneSelected=0;
        craneYaw=craneSpread=0;
        craneYawCommand=0;
        craneCameraOrbit=false;
        eye={5.5f,4,9};
        target={0,1.4f,0};
        cameraUp={0,1,0};
        """, "K": """
        if(action==GLFW_PRESS) {
            if(key==GLFW_KEY_1) craneArms[0].motion.SetRunning(true);
            if(key==GLFW_KEY_2) craneArms[0].motion.SetRunning(false);
            if(key==GLFW_KEY_3) craneArms[1].motion.SetRunning(true);
            if(key==GLFW_KEY_4) craneArms[1].motion.SetRunning(false);
            if(craneToggleRotation && (key==GLFW_KEY_5 || key==GLFW_KEY_6)) {
                int direction=key==GLFW_KEY_5 ? 1 : -1;
                craneYawCommand=craneYawCommand==direction ? 0 : direction;
            }
            if(key==GLFW_KEY_L) craneSelected=0;
            if(key==GLFW_KEY_R) craneSelected=1;

            int& steps=craneArms[craneSelected].inward;
            if(key==GLFW_KEY_RIGHT) steps=std::min(steps+1,5);
            if(key==GLFW_KEY_LEFT) steps=std::max(steps-1,0);

            if(key==GLFW_KEY_O) craneCameraOrbit=!craneCameraOrbit;
            bool plus=key==GLFW_KEY_KP_ADD || (key==GLFW_KEY_EQUAL && (mods&GLFW_MOD_SHIFT));
            bool minus=key==GLFW_KEY_KP_SUBTRACT || key==GLFW_KEY_MINUS;
            if(plus || minus) {
                glm::vec3 nextEye=eye+glm::vec3(0,0,plus ? 0.5f : -0.5f);
                // 수직 위에서는 시선과 cameraUp이 평행해집니다.
                if(glm::length(glm::vec2(nextEye.x-target.x,nextEye.z-target.z))>=0.5f)
                    eye=nextEye;
            }
            if(key==GLFW_KEY_S) OnReset();
            if(key==GLFW_KEY_Q) glfwSetWindowShouldClose(window,true);
        }
        """, "U": """
        int positive=glfwGetKey(window,GLFW_KEY_5)==GLFW_PRESS ? 1 : 0;
        int negative=glfwGetKey(window,GLFW_KEY_6)==GLFW_PRESS ? 1 : 0;
        UpdateCraneMotion(dt,positive-negative);
        if(craneCameraOrbit)
            eye=target+glm::vec3(R(40.0f*dt,{0,1,0})*glm::vec4(eye-target,0));
        """, "D": """
        Box(T({0,-0.1f,0})*S({12,0.2f,10}),Green); // 바닥 윗면 y=0
        Box(T({0,craneBaseHeight/2,0})*S({1,craneBaseHeight,0.5f}),Yellow); // 받침대
        float columnHeight=cranePivotY-craneBeamHeight/2-craneBaseHeight;
        glm::mat4 column=R(craneYaw,{0,1,0})*T({0,craneBaseHeight+columnHeight/2,0});
        Box(column*S({0.3f,columnHeight,0.3f}),Yellow);
        Box(CraneBeam()*S({3,craneBeamHeight,0.5f}),Blue);
        for(int i=0; i<2; ++i) {
            glm::mat4 arm=CraneArmFrame(i);
            Box(arm*T({0,-craneArmLength/2,0})*S({0.2f,craneArmLength,0.2f}),Red);
            // 손의 윗면이 팔 끝과 닿도록 손 두께의 절반만큼 내립니다.
            Box(CraneHandFrame(arm)*T({0,-0.05f,0})*S({0.85f,0.1f,0.55f}),
                i==craneSelected ? Yellow : Blue);
        }
        """},
        "1차 저울형 크레인에서 나온 계층 변환 조합입니다. 1/2, 3/4는 각 팔 시작/수직 복귀, L/R은 선택, →/←는 안쪽/바깥쪽 한 칸입니다. 5/6을 누르는 동안 기둥이 돌고 팔이 벌어집니다. 놓으면 기둥은 멈추고 팔이 오므라듭니다. +/-는 카메라 Z 이동, O는 카메라 공전, S는 초기화, Q는 종료입니다.",
        "cranePivotY는 위 몸체 중심 높이, craneBeamHeight는 위 몸체의 두께, craneArmLength는 팔 길이입니다. craneStepX는 이동 한 칸입니다. 다섯 칸을 이동해도 중심을 넘지 않게 값을 정합니다. craneToggleRotation을 true로 바꾸면 5/6의 회전은 같은 키로 정지합니다. 팔이 벌어지는 시간은 실제 키를 누른 시간에 따릅니다.",
        "도형은 제출 코드의 몸체 높이 2.3, 두께 0.2, 팔 길이 1.0을 사용합니다. 초기 팔 관절은 몸체 아랫면 y=2.2입니다. 두 팔은 각자의 motion을 읽고, 손에는 팔의 끝점과 전체 Y축 회전만 전달합니다. Q/S/O를 다른 기능과 합칠 때 키 역할을 확인하세요.",
        [("CraneArmFrame(index)", [("index", "0은 왼쪽 팔, 1은 오른쪽 팔입니다. 반환값은 길이 배율을 곱하기 전 팔의 관절 행렬입니다.")]),
         ("CraneHandFrame(armFrame)", [("armFrame", "CraneArmFrame이 만든 행렬입니다. 팔의 아랫면 위치를 구한 뒤 Y축 방향만 적용합니다.")]),
         ("UpdateCraneMotion(dt, heldDirection)", [("dt", "지난 프레임부터 흐른 시간(초)입니다."), ("heldDirection", "5만 누르면 +1, 6만 누르면 -1, 두 값이 같으면 0입니다. 토글 모드에서는 craneYawCommand가 회전 방향을 정합니다.")])],
        ("A09","T05","T08","I02","P04")),
    extra("X03", "그네 진자·전체 Y축 회전·가까워지면 크기 축소", {
        "G": """
        const glm::vec3 swingPivot(0,2.7f,0); // 줄 위쪽, 회전축이 지나는 점
        const glm::vec3 swingSeatLocal(0,-2,0); // 경첩 기준 좌석 중심
        const float swingBoxFull=0.4f, swingBoxMin=0.12f;
        const float swingNear=0.5f, swingFar=1.8f;
        float swingTime=0, swingAmplitude=30, swingYaw=0;
        float swingYawSpeed=0;
        bool swingPlaying=false;

        glm::mat4 SwingFrame()
        {
            float angle=swingAmplitude*std::sin(2.0f*swingTime);
            return R(swingYaw,{0,1,0})*T(swingPivot)*R(angle,{1,0,0});
        }
        float SwingFloorBoxSize(glm::mat4 frame)
        {
            glm::vec3 seatWorld(frame*glm::vec4(swingSeatLocal,1));
            glm::vec3 boxReference(0,swingBoxFull/2,0);
            float distance=glm::length(seatWorld-boxReference);
            float u=std::clamp((distance-swingNear)/(swingFar-swingNear),0.0f,1.0f);
            return glm::mix(swingBoxMin,swingBoxFull,u);
        }
        """, "R": """
        use2D=false;
        swingTime=swingYaw=swingYawSpeed=0;
        swingAmplitude=30;
        swingPlaying=false;
        """, "K": """
        if(action==GLFW_PRESS) {
            if(key==GLFW_KEY_P) swingPlaying=true;
            if(key==GLFW_KEY_S) {
                swingPlaying=false;
                swingYawSpeed=0;
            }
            if(key==GLFW_KEY_Y) swingYawSpeed=(mods&GLFW_MOD_SHIFT) ? -40.0f : 40.0f;
            bool plus=key==GLFW_KEY_KP_ADD || (key==GLFW_KEY_EQUAL && (mods&GLFW_MOD_SHIFT));
            bool minus=key==GLFW_KEY_KP_SUBTRACT || key==GLFW_KEY_MINUS;
            if(plus) swingAmplitude=std::min(swingAmplitude+10.0f,180.0f);
            if(minus) swingAmplitude=std::max(swingAmplitude-10.0f,10.0f);
            if(key==GLFW_KEY_Q) glfwSetWindowShouldClose(window,true);
        }
        """, "U": """
        if(swingPlaying) swingTime+=dt;
        swingYaw+=swingYawSpeed*dt;
        """, "D": """
        CheckerFloor(8,1.0f,0.0f,Blue,{0.85f,0.85f,0.85f}); // 기능 D11의 G 필요
        glm::mat4 whole=R(swingYaw,{0,1,0});
        for(float x : {-1.5f,1.5f})
            Box(whole*T({x,1.5f,0})*S({0.25f,3,0.25f}),Yellow); // 기둥
        Box(whole*T({0,2.85f,0})*S({3.25f,0.3f,0.3f}),Yellow); // 가로대

        glm::mat4 swing=SwingFrame(); // 경첩 기준으로 배치하고 전체 Y축 회전까지 적용
        for(float x : {-0.65f,0.65f})
            Box(swing*T({x,-1,0})*S({0.06f,2,0.06f}),Blue); // 줄
        Box(swing*T(swingSeatLocal)*S({1.5f,0.1f,0.5f}),Blue); // 좌석
        Box(swing*T(swingSeatLocal+glm::vec3(0,0.3f,0))*S({0.3f,0.5f,0.3f}),Red); // 사람

        float size=SwingFloorBoxSize(swing);
        Box(T({0,size/2,0})*S(glm::vec3(size)),Green); // y=0에 계속 닿게 중심도 조절
        """},
        "작년도 그네에서 나온 조합입니다. 먼저 기능 D11의 G 한 칸을 전역에 넣고 X03을 붙입니다. P는 진자 시작, S는 현재 각도에서 두 애니메이션 정지, Y/Shift+Y는 전체 회전 방향입니다. +/-는 진폭을 10도씩 바꿉니다. F5로 초기화합니다.",
        "swingAmplitude=한쪽 최대각(초기 30도, 범위 10~180도), sin 안의 2.0=라디안/초, swingNear/Far=최소/원래 크기에 도달하는 거리, swingBoxMin/Full=작아졌을 때/원래 한 변 길이입니다. 줄 길이를 바꾸면 좌석 위치와 줄의 중심/길이를 함께 조정합니다.",
        "바닥과 작은 상자에는 whole을 곱하지 않습니다. 거리를 계산할 때 좌석의 현재 월드 위치와 작은 상자의 고정 기준점을 이용합니다. swingFar는 swingNear보다 커야 합니다. 크기가 달라질 때 상자 중심을 새 크기의 절반으로 맞춥니다. 기본 sin은 수직에서 출발합니다. 처음부터 최대 기울기를 원하면 cos를 사용합니다.",
        [("SwingFloorBoxSize(frame)", [("frame", "SwingFrame의 진자·전체 회전 행렬입니다. 이 행렬로 좌석 중심을 월드 좌표로 바꿉니다. 반환값은 작은 육면체의 한 변 길이입니다.")])],
        ("D11","T04","T08","A02","A04")),
]


HEADER = clean("""
단일 CPP 시험 참고서 — 변환 중심 / 조명 선택 / 오프라인 복사 가능

가져갈 파일: ExamReference.cpp 하나입니다. 주석 자료와 실행용 기본 코드가 함께 있습니다.
준비 범위: 기존 기능 57개, 독립 왕복 A09, 조명 4개, 변환 조합 3개.
그대로 실행하면 노란 상자 하나가 보입니다. Esc 종료, F5 초기화입니다.
환경: 기존 수업의 C++17 이상 / x64 / OpenGL 3.3 / GLFW / GLEW / GLM.
링크 라이브러리: opengl32.lib, glew32.lib, glfw3.lib.
셰이더는 파일 안에 있습니다. 별도 문서/셰이더/그림/CPP는 필요하지 않습니다.
GLFW/GLEW/GLM 헤더·라이브러리와 필요한 DLL은 시험 PC의 기존 설정을 사용합니다.

[사용 순서]
1. Ctrl+F로 '기능 T04'처럼 찾습니다. 기능별 G/R/K/M/C/U/D 코드 칸을 확인합니다.
2. 코드 칸의 시작/끝 주석 구분자를 제외한 내부 코드만 복사합니다.
3. Ctrl+F로 '작업 전역' 또는 '작업 OnDraw'를 찾아 실제 코드 영역에 붙입니다.
4. OnReset/OnKey 등 기존 함수의 중괄호 안에 넣습니다. 같은 이름의 함수를 또 만들지 않습니다.
5. OnDraw의 기본 노란 상자 한 줄은 원하는 그리기로 교체합니다. 선언은 함수 밖 G에 둡니다.
6. 기능 둘을 합치면 같은 물체의 위치·각도 변수를 하나로 통일합니다.
7. 주석 자료 전체의 주석을 풀지 않습니다. 필요한 코드만 복사합니다.

[붙일 위치]
G = 작업 전역: 변수 / 보조 함수. R = 작업 OnReset: 초기값.
K = 작업 OnKey: 키 입력. M = 작업 OnMouse: 클릭/놓기. C = 작업 OnCursor: 마우스 이동.
U = 작업 OnUpdate: 시간에 따른 상태 변경. D = 작업 OnDraw: 그리기.

[변환에서 먼저 찾을 것]
그리기: D06 육면체/바닥, D07 구, D11 체커 바닥.
기초: T01 이동, T02 자기 중심 회전, T03 크기, T04 특정 점 중심/그룹 회전.
조립: T05 관절, T06 공전, T07 위성, T08 골라서 축 회전/시작/정지.
조합: X01 시소+손잡이+전체 회전. A02 왕복 기울기. A03 목표까지 보간.
입력: I01 한 번 누르기, I02 누르는 동안 이동, I06 바닥 클릭 위치에 육면체.
방: D12 방, C08 경계 제한, C09 튕김, C10 장애물, M08 경사, A08 여는 바닥.
조명: L01 켜기/끄기, L02 광원 공전, L03 점광원/방향광, L04 재질/반짝임.

[기출에서 바로 찾기]
1차 저울형 크레인: '기능 X02' 검색. 몸체와 관절 배치부터 그린 뒤 팔 끝과 손을 연결합니다.
  손 수평은 끝점 위치만 가져오고 Y축 회전만 적용. 선택 색과 5단계 이동, 누르는 동안 벌어짐은 X02.
  카메라만 구현할 때는 X02의 +/-와 O 처리 및 OnUpdate 카메라 부분을 참고하세요. 한 칸 공전은 P04.
작년도 그네: '기능 X03' 검색. D11의 G로 체커 바닥을 준비하고, 기둥과 가로대를 그립니다.
  줄·좌석·사람에는 같은 경첩 행렬을 적용. 좌석 중심의 월드 위치로 작은 상자의 크기를 계산합니다.
  P/S는 진자 시작/정지, +/-는 진폭, Y/Shift+Y는 전체 반대 방향 회전입니다.
  새 문제에서는 먼저 회전축, 같이 움직일 부품, 고정할 부품을 적고 키는 문제에 맞춰 배정하세요.

[제출 코드에서 다시 확인할 순서]
1. 고정 장면부터 그립니다. 제출 코드처럼 Box(T(중심)*S(전체크기),색)로 몸체·팔·손을 배치합니다.
2. 팔의 윗끝을 회전축으로 잡습니다. 팔 중심 y=1.7, 길이 1.0이므로 윗끝은 1.7+1.0/2=2.2입니다.
   제출 코드의 pivot.y=1.7은 팔 중심이라 흔들면 윗끝이 몸체에서 벗어납니다. X02의 CraneArmFrame을 참고하세요.
3. 왼팔부터 '눌렀을 때 상태 변경, Update에서 시간 누적, Draw에서 각도 사용'을 연결합니다.
   제출 코드에서는 center2가 D/U에서 사용되지 않았고, tilt/tilt2가 둘 다 waveAngle을 읽었습니다.
   A09에서 1/2를 먼저 시험한 뒤 3/4를 붙입니다. 1을 눌렀을 때 오른팔은 그대로, 2를 누르면 왼팔은 수직인지 봅니다.
4. 손은 팔 끝 위치를 계산해 그립니다. 손 방향에는 Y축 회전만 넣으면 팔이 흔들려도 수평입니다.
   X02의 CraneHandFrame이 계산한 위치에서 손 두께의 절반을 내리면 손 윗면이 팔 끝에 닿습니다.
5. 5/6과 S를 확인합니다. 제출 코드의 center는 5/6에서 true만 되므로 회전 정지 입력이 없었습니다.
   X02는 누르는 동안 회전합니다. 토글이 필요하면 craneToggleRotation을 true로 바꿉니다.
   S/F5에서 두 팔 시간과 실행 상태, 전체 회전, 선택, 단계, 카메라를 함께 초기화합니다.
6. 카메라 명령을 구분합니다. O 공전은 target 고정, eye만 회전. P03의 제자리 회전은 eye 고정, target만 회전.
   두 값을 같이 더하면 P02처럼 카메라와 시선이 같이 이동합니다. 크레인의 +/-는 eye.z만 변경합니다.

[변환 공식 — 오른쪽부터 적용]
T(position)*R(angle,axis)*S(size) : 크기 변경 후 자기 중심 회전, 마지막에 배치.
T(pivot)*R(angle,axis)*T(-pivot)*기존모델 : 기존 배치 전체를 특정 점 중심으로 회전.
T(center)*R(orbit,axis)*T({radius,0,0}) : center 주위로 공전.
parent*local : 자식이 부모 이동/회전을 따라감. 부모 S까지 곱하면 자식 위치/크기도 늘어남.
R의 angle은 도(degree). std::sin/cos에는 glm::radians(angle)을 전달.
Box는 한 변 1, Sphere는 반지름 1. S({2,2,2})이면 상자 한 변 2, 구 반지름 2.
3D +Y는 위. 2D는 왼쪽 위가 (0,0), 아래로 Y 증가. 두 좌표계를 섞지 않음.
속도*dt는 이번 프레임 이동량. 각도+=각속도*dt. dt 단위는 초.

[자주 막히는 부분]
키: if(key==GLFW_KEY_P)로 비교. if(GLFW_KEY_P)는 상수 검사라 항상 참.
한 번 누르기: action==GLFW_PRESS. 연속 이동: OnUpdate에서 glfwGetKey 사용.
OnKey 앞의 return은 뒤에 합친 다른 기능 처리까지 막을 수 있음. 조건 블록으로 묶기.
위치/각도는 G에 저장. OnDraw에서 매번 0으로 다시 선언하면 움직이지 않음.
그리기 함수에 바뀐 변수를 실제로 전달. Box(glm::mat4(1),...)만 쓰면 원점 고정.
같은 물체에 변환을 두 번 곱하지 않음. 회전할 부품에만 공통 행렬을 붙임.
표시된 벽/문과 물리 충돌은 별도. 문을 열었다고 충돌까지 자동 해제되지 않음.
main 중복 오류: 프로젝트에서 이 CPP 하나만 빌드하도록 설정.

[전체 목차 — 상세 내용은 '기능 번호'로 검색]
""")


def comment(text):
    assert "/*" not in text and "*/" not in text, "중첩 주석 금지"
    assert not any(line.rstrip().endswith("\\") for line in text.splitlines()), "주석 줄 연결 금지"
    return "/*\n" + text.rstrip() + "\n*/\n"


def feature_text(feature):
    f = feature
    text = f"기능 {f['id']} | {f['title']} | {f['mode']}\n검색어: {f['keywords']}\n하는 일: {f['use']}"
    text += "\n붙일 곳: " + " / ".join(slot+"="+SLOTS[slot] for slot in SLOTS if slot in f['blocks'])
    parts = [comment(text)]
    for slot in SLOTS:
        if slot in f["blocks"]:
            parts += [f"// COPY_BEGIN {f['id']} {slot} — {SLOTS[slot]}; 아래 주석 안의 코드만 복사\n" + comment(f["blocks"][slot]) + f"// COPY_END {f['id']} {slot}\n"]
    detail = "바꿀 값: " + f["change"] + "\n주의: " + f["caution"]
    if f["related"]:
        detail += "\n같이 찾기: " + ", ".join(f["related"])
    detail += "\n인자 설명:"
    for signature, arguments in f["arguments"]:
        detail += "\n  " + signature
        for parameter, meaning in arguments:
            detail += "\n    " + parameter + ": " + meaning
    if not f["arguments"]:
        detail += " 위의 바꿀 값과 공통 변환 공식을 참고합니다."
    parts += [comment(detail)]
    return "\n".join(parts)


def build():
    ordered = sorted(FEATURES + EXTRAS, key=lambda f: ("TXAIMDCPL".index(f["id"][0]), f["id"]))
    index = [f"{f['id']}  {f['title']}" for f in ordered]
    header = comment(HEADER + "\n" + "\n".join(index))
    base = make_base()
    document = (ROOT / "Markdown" / "기능_조합.md").read_text(encoding="utf-8-sig")
    document = re.sub(r"\[([^\]]+)\]\([^\)]+\)", r"\1", document)
    document = document.replace("```cpp", "[복사할 코드]").replace("```", "[코드 끝]").replace("`", "")
    document = document.replace("코드는 기능모음집, 각 코드의 의미는 사용 참고서에서 확인합니다.", "코드와 사용법은 이 파일의 '기능 번호'로 검색합니다.")
    document = document.replace("base의 Ground()", "이 파일의 Ground()")
    tail = "\n".join(feature_text(f) for f in ordered)
    return header + "\n// ACTIVE_BASE_BEGIN\n" + base + "\n// ACTIVE_BASE_END\n\n" + tail + "\n" + comment("조합 안내 — 같은 물체의 상태를 공유하기\n\n" + document)


if __name__ == "__main__":
    result = build()
    OUTPUT.write_text(result, encoding="utf-8-sig", newline="\n")
    print(f"생성: {OUTPUT.name}; 기능과 조합 {len(FEATURES)+len(EXTRAS)}개; {len(result.splitlines())}줄")

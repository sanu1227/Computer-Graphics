"""실제 CPP 주석에서 코드를 꺼내 빌드하고, 조명 및 변환 조합을 숨김 창으로 검사한다."""
from pathlib import Path
import re
import shutil
import subprocess
import sys

from feature_catalog import FEATURES, SLOTS
from make_single_cpp import EXTRAS, OUTPUT, ROOT, build, replace_function

WORK = ROOT / ".validation" / "single_cpp"
WORK.mkdir(parents=True, exist_ok=True)
(WORK / "examples").mkdir(exist_ok=True)
source = OUTPUT.read_text(encoding="utf-8-sig")
assert source == build(), "생성기와 실제 CPP가 다릅니다. make_single_cpp.py를 실행하세요."
active = source.split("// ACTIVE_BASE_BEGIN\n", 1)[1].split("\n// ACTIVE_BASE_END", 1)[0]
pattern = r"^// COPY_BEGIN ([A-Z]\d{2}) ([GRKMCUD])[^\n]*\n/\*\n(.*?)\n\*/\n// COPY_END \1 \2$"
found = re.findall(pattern, source, re.M | re.S)
blocks = {(id, slot): code for id, slot, code in found}
expected = {(f["id"], slot): code for f in FEATURES + EXTRAS for slot, code in f["blocks"].items()}
assert len(found) == len(blocks) and blocks == expected, "복사 코드 누락/변조/중복"
assert "#include \"" not in active, "별도 로컬 헤더에 의존합니다."
assert len(re.findall(r"^int main\(", active, re.M)) == 1
assert source.count("/*") == source.count("*/")
print(f"PASS: 실제 CPP의 기능 {len(FEATURES)+len(EXTRAS)}개, 복사 코드 {len(blocks)}칸 일치", flush=True)

# 기존 검증기를 새 기본 코드 + 실제 주석에서 꺼낸 57개 코드에 연결합니다.
catalog = WORK / "catalog"
(catalog / "Markdown").mkdir(parents=True, exist_ok=True)
(catalog / "base.cpp").write_text(active, encoding="utf-8-sig")
for name in ("feature_catalog.py", "validate_catalog.py", "build-check.ps1"):
    shutil.copy2(ROOT / name, catalog / name)
shutil.copy2(ROOT / "Markdown" / "기능_조합.md", catalog / "Markdown" / "기능_조합.md")
document = []
for f in FEATURES:
    document.append("## " + f["id"] + " " + f["title"])
    for slot in SLOTS:
        if (f["id"], slot) in blocks:
            document.append("```cpp\n" + blocks[f["id"], slot] + "\n```")
(catalog / "Markdown" / "기능모음집.md").write_text("\n\n".join(document), encoding="utf-8")
subprocess.run([sys.executable, str(catalog / "validate_catalog.py")], check=True)

signatures = {"R": "OnReset()", "K": "OnKey(int key,int action,int mods)",
              "M": "OnMouse(int button,int action)", "C": "OnCursor()",
              "U": "OnUpdate(float dt)", "D": "OnDraw()"}
definitions = []
checks = []
for f in EXTRAS:
    id = f["id"]
    definitions.append("namespace " + id + " {")
    if id == "X03":
        definitions.append(blocks["D11", "G"])
    definitions.append(blocks.get((id, "G"), ""))
    for slot, signature in signatures.items():
        definitions += ["void " + signature + " {\n" + blocks.get((id, slot), "") + "\n}"]
    definitions += ["}"]
    checks += [id + "::OnReset();BeginFrame();" + id + "::OnDraw();",
               'Require(glGetError()==GL_NO_ERROR,"' + id + ' render");']

checks += [r'''
// 일반 확대/회전에서 변환된 접선과 법선이 수직인지 확인합니다.
glm::mat4 model=R(37,{0,1,0})*R(21,{1,0,0})*S({2,0.3f,4});
glm::vec3 a(1,0,0),b(0,1,1),n=glm::normalize(glm::cross(a,b));
glm::mat3 linear(model),normalMatrix=glm::transpose(glm::inverse(linear));
glm::vec3 normal=glm::normalize(normalMatrix*n);
Require(std::abs(glm::dot(normal,linear*a))<0.001f &&
        std::abs(glm::dot(normal,linear*b))<0.001f,"nonuniform normal matrix");

L01::OnReset();
L01::OnKey(GLFW_KEY_L,GLFW_REPEAT,0);
Require(lightOn,"light repeat ignored");
L01::OnKey(GLFW_KEY_L,GLFW_PRESS,0);
Require(!lightOn,"light press toggles");
L01::OnKey(GLFW_KEY_L,GLFW_RELEASE,0);
Require(!lightOn,"light release ignored");
L02::OnReset(); L02::OnUpdate(0.1f);
Require(Near(L02::lampAngle,0),"lamp initially stopped");
L02::OnKey(GLFW_KEY_P,GLFW_PRESS,0);L02::OnUpdate(2);
Require(Near(L02::lampAngle,90),"lamp 45 degrees per second");
Require(Near(lightPosition.x,0)&&Near(lightPosition.y,3)&&Near(lightPosition.z,-4),"lamp orbit location");
L02::OnKey(GLFW_KEY_S,GLFW_PRESS,0);L02::OnUpdate(1);
Require(Near(L02::lampAngle,90),"lamp stops");
L03::OnReset();L03::OnKey(GLFW_KEY_2,GLFW_PRESS,0);
Require(!pointLight,"directional selection");
L03::OnKey(GLFW_KEY_1,GLFW_PRESS,0);
Require(pointLight,"point selection");
L04::OnReset();BeginFrame();L04::OnDraw();
Require(Near(specularStrength,0.7f)&&Near(shininess,64),"material restored after draw");
X01::OnReset();
for(int i=0;i<20;++i) X01::OnKey(GLFW_KEY_A,GLFW_PRESS,0);
Require(Near(X01::seesawAngle,30),"seesaw tilt clamp");
X01::OnKey(GLFW_KEY_Y,GLFW_PRESS,GLFW_MOD_SHIFT);
Require(Near(X01::assemblyAngle,-5),"whole reverse rotation");
glm::vec3 pivot(0,1.4f,0);
glm::mat4 tilt=T(pivot)*R(X01::seesawAngle,{0,0,1})*T(-pivot);
Require(glm::length(glm::vec3(tilt*glm::vec4(pivot,1))-pivot)<0.001f,"hinge stays fixed");
float referenceDistance=glm::length(glm::vec3(1.2f,1.8f,0)-pivot);
Require(Near(glm::length(glm::vec3(tilt*glm::vec4(1.2f,1.8f,0,1))-pivot),referenceDistance),"handle follows rigid tilt");

// 저장한 실행 상태가 각 팔에 독립적으로 적용되는지 확인합니다.
A09::OnReset();
A09::OnKey(GLFW_KEY_1,GLFW_PRESS,0);
A09::OnUpdate(0.4f);
Require(A09::leftMotion.Angle(60,2.6f)>30 && Near(A09::rightMotion.Angle(60,2.6f),0),
        "only left arm starts");
A09::OnKey(GLFW_KEY_3,GLFW_PRESS,0);
A09::OnUpdate(0.1f);
float rightSeconds=A09::rightMotion.seconds;
A09::OnKey(GLFW_KEY_2,GLFW_PRESS,0);
A09::OnUpdate(0.2f);
Require(Near(A09::leftMotion.Angle(60,2.6f),0) && Near(A09::rightMotion.seconds,rightSeconds+0.2f),
        "left arm returns without affecting right arm");

// 크레인의 왼쪽을 안쪽 끝까지 이동하면 왼쪽 관절이 올라갑니다.
X02::OnReset();
float beamBottom=X02::cranePivotY-X02::craneBeamHeight/2;
Require(Near(X02::CraneArmFrame(0)[3].y,beamBottom) &&
        Near(X02::CraneArmFrame(1)[3].y,beamBottom),"crane initial pivot at beam underside");
for(int i=0;i<8;++i) X02::OnKey(GLFW_KEY_RIGHT,GLFW_PRESS,0);
Require(X02::craneArms[0].inward==5 && X02::craneArms[1].inward==0,"crane selected step clamp");
Require(X02::CraneArmFrame(0)[3].y>beamBottom &&
        X02::CraneArmFrame(1)[3].y<beamBottom,"crane front beam tilt");
X02::OnKey(GLFW_KEY_1,GLFW_PRESS,0);
X02::UpdateCraneMotion(0.2f,-1);
Require(Near(X02::craneSpread,20) && Near(X02::craneYaw,-11),"crane spreads while rotating");
glm::mat4 arm=X02::CraneArmFrame(0), hand=X02::CraneHandFrame(arm);
float armX=-X02::craneOuterX+X02::craneStepX*5;
glm::vec3 attached(X02::CraneBeam()*glm::vec4(armX,-X02::craneBeamHeight/2,0,1));
Require(glm::length(glm::vec3(arm[3])-attached)<0.001f,"moving arm remains attached below beam");
Require(glm::length(glm::vec3(hand[3])-glm::vec3(arm*glm::vec4(0,-X02::craneArmLength,0,1)))<0.001f,
        "hand connects to moving tip");
Require(glm::length(glm::vec3(hand[1])-glm::vec3(0,1,0))<0.001f,"hand stays horizontal");
X02::UpdateCraneMotion(0.2f,0);
Require(Near(X02::craneSpread,0) && Near(X02::craneYaw,-11),"crane release returns spread only");
X02::OnKey(GLFW_KEY_2,GLFW_PRESS,0);
Require(!X02::craneArms[0].motion.running && X02::craneArms[0].inward==5 &&
        glm::length(glm::vec3(X02::CraneArmFrame(0)[1])-glm::vec3(0,1,0))<0.001f,"crane stop restores vertical");
glm::vec3 initialEye=eye;
X02::OnKey(GLFW_KEY_EQUAL,GLFW_PRESS,GLFW_MOD_SHIFT);
Require(glm::length(eye-initialEye-glm::vec3(0,0,0.5f))<0.001f,"crane camera world z step");
X02::OnKey(GLFW_KEY_O,GLFW_PRESS,0);
float cameraRadius=glm::length(eye-target);
X02::OnUpdate(0.125f);
Require(Near(glm::length(eye-target),cameraRadius) && glm::length(eye-initialEye)>0.1f,
        "crane camera orbit preserves radius");
X02::OnKey(GLFW_KEY_S,GLFW_PRESS,0);
Require(Near(X02::craneYaw,0) && X02::craneArms[0].inward==0 && !X02::craneCameraOrbit,"crane reset");
X02::craneToggleRotation=true;
X02::OnKey(GLFW_KEY_5,GLFW_PRESS,0);
X02::UpdateCraneMotion(0.2f,1);
X02::OnKey(GLFW_KEY_5,GLFW_RELEASE,0);
X02::UpdateCraneMotion(0.2f,0);
Require(Near(X02::craneYaw,22) && Near(X02::craneSpread,0),"toggle yaw persists but spread stops on release");
X02::OnKey(GLFW_KEY_5,GLFW_PRESS,0);
X02::UpdateCraneMotion(0.2f,0);
Require(Near(X02::craneYaw,22) && X02::craneYawCommand==0,"same key stops toggle yaw");
X02::OnKey(GLFW_KEY_6,GLFW_PRESS,0);
X02::OnKey(GLFW_KEY_S,GLFW_PRESS,0);
Require(X02::craneYawCommand==0 && Near(X02::craneYaw,0),"reset clears the latched rotation");
X02::craneToggleRotation=false;

// 그네가 가까울 때 작고, 멀어지면 커집니다. 전체 회전은 이 거리 관계를 유지합니다.
X03::OnReset();
float closeSize=X03::SwingFloorBoxSize(X03::SwingFrame());
for(int i=0;i<20;++i) X03::OnKey(GLFW_KEY_KP_ADD,GLFW_PRESS,0);
Require(Near(X03::swingAmplitude,180),"swing maximum amplitude");
X03::OnKey(GLFW_KEY_P,GLFW_PRESS,0);
X03::OnUpdate(0.78539816f);
float farSize=X03::SwingFloorBoxSize(X03::SwingFrame());
Require(Near(closeSize,X03::swingBoxMin) && Near(farSize,X03::swingBoxFull),"swing proximity controls scale");
X03::OnKey(GLFW_KEY_Y,GLFW_PRESS,GLFW_MOD_SHIFT);
X03::OnUpdate(0);
Require(Near(X03::swingYawSpeed,-40),"swing yaw direction");
X03::OnKey(GLFW_KEY_S,GLFW_PRESS,0);
float stoppedTime=X03::swingTime;
X03::OnUpdate(0.5f);
Require(Near(X03::swingTime,stoppedTime) && Near(X03::swingYaw,0),"swing stop freezes both motions");
for(int i=0;i<20;++i) X03::OnKey(GLFW_KEY_MINUS,GLFW_PRESS,0);
Require(Near(X03::swingAmplitude,10),"swing minimum amplitude");

// 셰이더 결과의 중심 픽셀을 읽습니다. 실제 광원 방향/켜짐/재질이 화면에 반영되어야 합니다.
use2D=false; eye={0,0,5};target={0,0,0};cameraUp={0,1,0};perspective=false;
lightingEnabled=true;lightOn=true;pointLight=true;twoSidedLighting=true;unlitObject=false;
lightPosition={0,0,4};lightColor={1,1,1};lightAttenuation=0;
ambientStrength=0.1f;diffuseStrength=0.6f;specularStrength=0;shininess=32;
auto sample=[&](bool reverse=false) {
    BeginFrame();
    std::vector<glm::vec3> face={{-2,-2,0},{2,-2,0},{2,2,0},{-2,2,0}};
    if(reverse) std::reverse(face.begin(),face.end());
    Primitive(GL_TRIANGLE_FAN,face,glm::mat4(1),{0.5f,0.5f,0.5f});
    unsigned char p[3]{};
    glReadPixels(framebufferWidth/2,framebufferHeight/2,1,1,GL_RGB,GL_UNSIGNED_BYTE,p);
    Require(glGetError()==GL_NO_ERROR,"lighting pixel read");
    return int(p[0]);
};
int front=sample();
lightOn=false;int ambient=sample();
Require(front>ambient+45 && ambient>3,"diffuse versus ambient");
lightOn=true;lightPosition={0,0,-4};int behind=sample();
Require(std::abs(behind-ambient)<=2,"back light does not brighten front");
lightPosition={0,0,4};specularStrength=0.3f;int shiny=sample();
Require(shiny>front+40,"specular highlight");
specularStrength=0;int backface=sample(true);
Require(std::abs(backface-front)<=3,"two sided lighting");
twoSidedLighting=false;int oneSide=sample(true);
Require(oneSide<front-40,"one sided backface dark");
twoSidedLighting=true;pointLight=false;lightDirection={0,0,-1};int directional=sample();
lightPosition={0,0,-100};int movedPoint=sample();
Require(std::abs(directional-movedPoint)<=1 && directional>ambient+45,"direction ignores point position");
lightingEnabled=false;int unlit=sample();
Require(std::abs(unlit-128)<=2,"unlit fixed color");
lightingEnabled=true;pointLight=true;lightPosition={0,0,4};unlitObject=true;
Require(std::abs(sample()-128)<=2,"object bypass");
unlitObject=false;lightAttenuation=0.2f;int faded=sample();
Require(faded<front-20 && faded>ambient,"point distance attenuation");

// 화면 분할에서도 SetView의 시점을 사용합니다.
SetView(0,0,framebufferWidth,framebufferHeight,{5,0,0},{0,0,0},{0,1,0},true);
Require(glm::length(renderEye-glm::vec3(5,0,0))<0.001f,"viewport eye updated");
BeginFrame();Sphere(T({0,0,0})*R(35,{0,1,0})*S({2,0.5f,1}),Yellow);
Box(S({1,0,1}),Blue); // 0 크기인 프레임에서 역행렬 사용을 피합니다.
Require(glGetError()==GL_NO_ERROR,"lit scaled and singular objects");
lightingEnabled=false;lightOn=true;unlitObject=false;
eye={6,5,9};target={0,0,0};cameraUp={0,1,0};perspective=true;
std::cout<<"PASS: lighting modes, pixel responses, material, orbit, hinge, normal matrix\n";
''']
test = active.replace("// FEATURE_BLOCK_END", "\n".join(definitions) + "\n// FEATURE_BLOCK_END", 1)
test = replace_function(test, "OnCheck", "void OnCheck(){\n" + "\n".join(checks) + "\n}")
(WORK / "examples" / "02_lighting_composition.cpp").write_text(test, encoding="utf-8-sig")
shutil.copy2(OUTPUT, WORK / "examples" / "01_single.cpp")
shutil.copy2(ROOT / "build-check.ps1", WORK / "build-check.ps1")
powershell = shutil.which("pwsh") or shutil.which("powershell")
assert powershell
for number in ("01", "02"):
    subprocess.run([powershell, "-NoProfile", "-File", str(WORK / "build-check.ps1"),
                    "-Number", number, "-RunChecks"], check=True)
print((WORK / ".validation" / "02_lighting_composition" / "check.log").read_text(encoding="utf-8-sig").strip())
print("PASS: 단일 CPP 빌드/숨김 실행, 기존 57개 기능과 4개 조합, 독립 왕복, 조명 4개 및 변환 조합 3개")

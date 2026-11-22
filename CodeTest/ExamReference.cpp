/*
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
T01  이동
T02  제자리 회전
T03  크기 변경
T04  여러 부품 함께 회전
T05  관절에 부품 붙이기
T06  공전
T07  부모를 따라 도는 위성
T08  선택한 객체 축 회전·시작·정지
X01  시소 판·손잡이 함께 기울이기와 전체 회전
X02  팔 끝 위치 따라가기·손 수평 유지·선택 이동
X03  그네 진자·전체 Y축 회전·가까워지면 크기 축소
A01  일정 시간마다 실행
A02  부드러운 왕복 각도
A03  정해진 시간 동안 보간
A04  색·숫자 보간
A05  순서대로 움직이기
A06  윗부분 고정한 문 회전·축소
A07  정점 보간으로 모양 변경
A08  바닥 열기와 아래로 낙하
A09  두 부품 독립 왕복·시작·정지하면 원위치
I01  키 한 번·켜기 끄기
I02  키 누르는 동안 이동
I03  클릭 위치에 생성
I04  드래그
I05  겹친 도형 중 맨 위 선택
I06  클릭한 3D 바닥에 육면체 생성
M01  일정 속도 이동
M02  경계에서 반사
M03  지그재그 이동
M04  나선 이동
M05  격자 이동과 장애물
M06  꺾인 경로와 일정 간격 배치
M07  이동 방향 바라보기
M08  기울어진 바닥에서 미끄러짐
D01  점
D02  선·연결선·테두리
D03  삼각형
D04  사각형
D05  원
D06  육면체·바닥
D07  구
D08  사각뿔
D09  면 하나 그리기
D10  격자 바닥
D11  체커 바닥
D12  방 만들기·앞면·천장·바닥 선택
C01  점이 사각형 안인지
C02  사각형끼리 겹치는지
C03  가까우면 붙이기
C04  점프와 바닥 착지
C05  장애물 윗면 착지
C06  닿은 도형 지우기
C07  도형을 조각으로 분할
C08  방 밖으로 나가지 않게 이동 제한
C09  3D 방의 벽·바닥·천장에서 반사
C10  3D 장애물에 막히면 방향 바꾸기
P01  카메라 위치·투영 전환
P02  카메라 앞뒤·옆 이동
P03  카메라 제자리 회전
P04  카메라 공전
P05  화면 분할
L01  선택 조명 켜기·끄기·위치·색
L02  광원 공전·반지름·높이·시작·정지
L03  점광원·방향광 선택
L04  재질·환경광·난반사·정반사·반짝임
*/

// ACTIVE_BASE_BEGIN
#include <GL/glew.h>
#include <GL/glfw3.h>
#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>
#include <GL/glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// ===== 공통 바탕: 여러 기능을 붙여도 아래 OpenGL 자원은 하나만 사용한다 =====
// 먼저 기능 블록의 [수정] 값을 바꾼다. 창·투영·그리기 방식을 바꿀 때만 이 영역을 고친다.
GLFWwindow *window = nullptr;
GLuint program = 0, vao = 0, vbo = 0;
GLint transformLocation = -1, colorLocation = -1;
int framebufferWidth = 960, framebufferHeight = 720;
// 2D 논리 해상도다. 화면 크기와 다르다. 바꾸면 블록의 경계·배치 좌표도 맞춰야 한다.
constexpr float CanvasWidth = 800, CanvasHeight = 600;
float mouseX = 0, mouseY = 0; // 2D 논리 좌표. 왼쪽 위 (0,0), 오른쪽 아래 (800,600).
bool use2D = false, perspective = true, wireframe = false;
glm::vec3 background(0.08f, 0.10f, 0.15f);
// eye=카메라 위치, target=바라보는 점, cameraUp=화면 위 방향. P02~P04 기능에서 이 값을 바꿉니다.
glm::vec3 eye(6, 5, 9), target(0), cameraUp(0, 1, 0);
glm::mat4 viewProjection(1);
const glm::vec3 Red(0.95f, 0.25f, 0.25f), Green(0.25f, 0.85f, 0.45f);
const glm::vec3 Blue(0.25f, 0.55f, 1), Yellow(1, 0.8f, 0.2f);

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

void Require(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}
bool Near(float a, float b)
{
    return std::abs(a - b) < 0.001f;
}
// 이동: p의 x/y/z가 각 축 이동량이다. 3D에서는 +Y가 위쪽이다.
glm::mat4 T(glm::vec3 p)
{
    return glm::translate(glm::mat4(1), p);
}
// 회전: degrees는 도 단위. {0,1,0}은 Y축. sin/cos에 넣는 라디안과 구분한다.
glm::mat4 R(float degrees, glm::vec3 axis)
{
    return glm::rotate(glm::mat4(1), glm::radians(degrees), axis);
}
// 크기 배율: {2,1,1}이면 X방향만 두 배. Box의 기본 한 변은 1, Sphere의 기본 반지름은 1.
glm::mat4 S(glm::vec3 size)
{
    return glm::scale(glm::mat4(1), size);
}

// position과 size는 중심과 전체 크기이다. halfWidth와 혼동하지 않는다.
bool HitRect(float x, float y, glm::vec2 center, glm::vec2 size)
{
    return std::abs(x - center.x) <= size.x / 2 && std::abs(y - center.y) <= size.y / 2;
}
bool OverlapRect(glm::vec2 a, glm::vec2 sizeA, glm::vec2 b, glm::vec2 sizeB)
{
    return std::abs(a.x - b.x) <= (sizeA.x + sizeB.x) / 2 &&
           std::abs(a.y - b.y) <= (sizeA.y + sizeB.y) / 2;
}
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
void Box(glm::mat4 model, glm::vec3 color)
{
    // model은 위치·회전·크기, color는 RGB(0~1)다. 같은 정점을 model만 바꿔 재사용한다.
    static const glm::vec3 p[] = {{-.5f, -.5f, .5f}, {.5f, -.5f, .5f},   {.5f, .5f, .5f},
                                  {-.5f, .5f, .5f},  {-.5f, -.5f, -.5f}, {.5f, -.5f, -.5f},
                                  {.5f, .5f, -.5f},  {-.5f, .5f, -.5f}};
    static const int faces[6][4] = {{0, 1, 2, 3}, {1, 5, 6, 2}, {5, 4, 7, 6},
                                    {4, 0, 3, 7}, {3, 2, 6, 7}, {4, 5, 1, 0}};
    for (int f = 0; f < 6; ++f)
        Primitive(GL_TRIANGLE_FAN, {p[faces[f][0]], p[faces[f][1]], p[faces[f][2]], p[faces[f][3]]},
                  model, lightingEnabled && !unlitObject ? color : color * (1.0f - 0.08f * f));
}
void Rect(glm::vec2 center, glm::vec2 size, glm::vec3 color, bool filled = true)
{
    Primitive(filled ? GL_TRIANGLE_FAN : GL_LINE_LOOP,
              {{-.5f, -.5f, 0}, {.5f, -.5f, 0}, {.5f, .5f, 0}, {-.5f, .5f, 0}},
              T({center.x, center.y, 0}) * S({size.x, size.y, 1}), color);
}
void Circle(glm::vec2 center, float radius, glm::vec3 color, bool filled = true)
{
    std::vector<glm::vec3> points;
    if (filled)
        points.push_back({center.x, center.y, 0});
    for (int i = 0; i <= (filled ? 48 : 47); ++i)
    {
        float a = glm::radians(360.0f * i / 48);
        points.push_back({center.x + radius * std::cos(a), center.y + radius * std::sin(a), 0});
    }
    Primitive(filled ? GL_TRIANGLE_FAN : GL_LINE_LOOP, points, glm::mat4(1), color);
}
void Sphere(glm::mat4 model, glm::vec3 color)
{
    static const std::vector<glm::vec3> points = [] {
        std::vector<glm::vec3> result;
        auto point = [](int row, int col) {
            float a = glm::radians(-90.0f + 180.0f * row / 12), b = glm::radians(360.0f * col / 24);
            return glm::vec3(std::cos(a) * std::cos(b), std::sin(a), std::cos(a) * std::sin(b));
        };
        for (int row = 0; row < 12; ++row)
            for (int col = 0; col < 24; ++col)
            {
                auto a = point(row, col), b = point(row, col + 1), c = point(row + 1, col + 1),
                     d = point(row + 1, col);
                if (row != 0)
                    result.insert(result.end(), {a, c, b});
                if (row != 11)
                    result.insert(result.end(), {a, d, c});
            }
        return result;
    }();
    // 구의 법선은 중심에서 표면으로 향합니다. 크기를 늘려도 역전치 행렬로 보정합니다.
static const std::vector<LitVertex> smooth = [&] {
    std::vector<LitVertex> result;
    for (auto p : points) result.push_back({p, glm::normalize(p)});
    return result;
}();
DrawVertices(GL_TRIANGLES, smooth, model, color, true);
}
// 광원 표시는 조명을 받지 않는 작은 구입니다. 실제 빛의 위치와 같은 값을 사용합니다.
void DrawLightMarker(float radius=0.12f)
{
    bool saved = unlitObject;
    unlitObject = true;
    Sphere(T(lightPosition)*S(glm::vec3(radius)), lightOn ? lightColor : glm::vec3(0.15f));
    unlitObject = saved;
}
void Ground()
{
    Box(T({0, -.15f, 0}) * S({10, .2f, 10}), {.3f, .35f, .4f});
}
void SetView(int x, int y, int width, int height, glm::vec3 from, glm::vec3 at, glm::vec3 up,
             bool usePerspective)
{
    if (width <= 0 || height <= 0)
        return;
    glViewport(x, y, width, height);
    renderEye = from; // 화면 분할에서도 현재 카메라로 반짝임을 계산합니다.
    float aspect = float(width) / height;
    glm::mat4 projection =
        usePerspective ? glm::perspective(glm::radians(45.0f), aspect, .1f, 100.0f)
                       : glm::ortho(-6.0f * aspect, 6.0f * aspect, -6.0f, 6.0f, .1f, 100.0f);
    viewProjection = projection * glm::lookAt(from, at, up);
}
void BeginFrame()
{
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glClearColor(background.r, background.g, background.b, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    if (use2D)
    {
        glDisable(GL_DEPTH_TEST);
        viewProjection = glm::ortho(0.0f, CanvasWidth, CanvasHeight, 0.0f, -10.0f, 10.0f);
    }
    else
    {
        glEnable(GL_DEPTH_TEST);
        SetView(0, 0, framebufferWidth, framebufferHeight, eye, target, cameraUp, perspective);
    }
}

// FEATURE_BLOCK_BEGIN
// ===== 작업 전역 =====
// 필요한 기능의 G 코드를 이 아래에 붙입니다. 변수와 보조 함수를 두는 곳입니다.
// FEATURE_BLOCK_END

// HOOK_BLOCK_BEGIN
// ===== 작업 OnReset =====
// 시작/F5 초기화. R 코드를 붙입니다. 서로 다른 기능의 use2D 설정을 통일하세요.
void OnReset()
{
    use2D = false;
}
// ===== 작업 OnKey =====
// 키 입력. K 코드를 붙입니다. key는 키 종류, action은 누름/반복/놓음, mods는 Shift 등입니다.
void OnKey(int key, int action, int mods)
{
}
// ===== 작업 OnMouse =====
// 클릭/놓기. M 코드를 붙입니다. button은 버튼 종류, action은 상태입니다.
void OnMouse(int button, int action)
{
}
// ===== 작업 OnCursor =====
// 마우스 이동. C 코드를 붙입니다. 현재 좌표는 mouseX, mouseY입니다.
void OnCursor()
{
}
// ===== 작업 OnUpdate =====
// 시간 갱신. U 코드를 붙입니다. dt는 이전 프레임 이후 지난 초입니다.
void OnUpdate(float dt)
{
}
// ===== 작업 OnDraw =====
// 그리기. D 코드를 붙입니다. 아래 기본 노란 상자 한 줄은 새 그리기로 교체합니다.
void OnDraw()
{
    Box(glm::mat4(1), Yellow);
}
void OnCheck()
{
    Require(Near(1, 1), "base");
}
// HOOK_BLOCK_END

void UpdateMouse()
{
    int width, height;
    double x, y;
    glfwGetWindowSize(window, &width, &height);
    glfwGetCursorPos(window, &x, &y);
    if (width > 0 && height > 0)
    {
        mouseX = float(x) * CanvasWidth / width;
        mouseY = float(y) * CanvasHeight / height;
    }
}
GLuint Compile(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[2048];
        glGetShaderInfoLog(shader, 2048, nullptr, log);
        throw std::runtime_error(log);
    }
    return shader;
}
int main(int argc, char **argv)
{
    bool check = argc > 1 && std::string(argv[1]) == "--check";
    try
    {
        Require(glfwInit() != 0, "GLFW init failed");
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        if (check)
            glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        window = glfwCreateWindow(960, 720, "OpenGL Single CPP Reference", nullptr, nullptr);
        Require(window != nullptr, "Window creation failed");
        glfwMakeContextCurrent(window);
        glewExperimental = GL_TRUE;
        Require(glewInit() == GLEW_OK, "GLEW init failed");
        while (glGetError() != GL_NO_ERROR)
        {
        }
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
        GLuint vertex = Compile(GL_VERTEX_SHADER, vs), fragment = Compile(GL_FRAGMENT_SHADER, fs);
        program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);
        GLint linked = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &linked);
        if (!linked)
        {
            char log[2048];
            glGetProgramInfoLog(program, 2048, nullptr, log);
            throw std::runtime_error(log);
        }
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        transformLocation = glGetUniformLocation(program, "transform");
        colorLocation = glGetUniformLocation(program, "color");
        modelLocation = glGetUniformLocation(program, "model");
        normalLocation = glGetUniformLocation(program, "normalMatrix");
        lightingLocation = glGetUniformLocation(program, "lightingEnabled");
        lightOnLocation = glGetUniformLocation(program, "lightOn");
        pointLightLocation = glGetUniformLocation(program, "pointLight");
        twoSidedLocation = glGetUniformLocation(program, "twoSidedLighting");
        lightPositionLocation = glGetUniformLocation(program, "lightPosition");
        lightColorLocation = glGetUniformLocation(program, "lightColor");
        lightDirectionLocation = glGetUniformLocation(program, "lightDirection");
        eyeLocation = glGetUniformLocation(program, "eyePosition");
        materialLocation = glGetUniformLocation(program, "material");
        attenuationLocation = glGetUniformLocation(program, "attenuation");
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(LitVertex),
                      reinterpret_cast<void*>(offsetof(LitVertex, position)));
glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(LitVertex),
                      reinterpret_cast<void*>(offsetof(LitVertex, normal)));
glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(0);
        glfwSetKeyCallback(window, [](GLFWwindow *, int key, int, int action, int mods) {
            if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
                glfwSetWindowShouldClose(window, true);
            if (key == GLFW_KEY_F5 && action == GLFW_PRESS)
                OnReset();
            OnKey(key, action, mods);
        });
        glfwSetMouseButtonCallback(window, [](GLFWwindow *, int button, int action, int) {
            UpdateMouse();
            OnMouse(button, action);
        });
        glfwSetCursorPosCallback(window, [](GLFWwindow *, double, double) {
            UpdateMouse();
            OnCursor();
        });
        glfwSwapInterval(check ? 0 : 1);
        OnReset();
        if (check)
        {
            OnCheck();
            OnReset();
        }
        double previous = glfwGetTime();
        int frames = 0;
        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            double now = glfwGetTime();
            float dt = check ? 1.0f / 60 : std::min(float(now - previous), 0.05f);
            previous = now;
            OnUpdate(dt);
            glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
            if (framebufferWidth > 0 && framebufferHeight > 0)
            {
                BeginFrame();
                OnDraw();
                if (check)
                    Require(glGetError() == GL_NO_ERROR, "OpenGL error");
                if (check && frames == 7)
                {
                    std::vector<unsigned char> pixels(framebufferWidth * framebufferHeight * 3);
                    glPixelStorei(GL_PACK_ALIGNMENT, 1);
                    glReadPixels(0, 0, framebufferWidth, framebufferHeight, GL_RGB,
                                 GL_UNSIGNED_BYTE, pixels.data());
                    Require(glGetError() == GL_NO_ERROR, "Pixel read error");
                    int changed = 0;
                    for (size_t i = 0; i < pixels.size(); i += 3)
                    {
                        bool different = false;
                        for (int c = 0; c < 3; ++c)
                            different = different ||
                                        std::abs(int(pixels[i + c]) - int(background[c] * 255)) > 5;
                        if (different)
                            ++changed;
                    }
                    Require(changed > 50, "No visible geometry in framebuffer");
                }
                glfwSwapBuffers(window);
            }
            if (check && ++frames >= 8)
                break;
        }
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        glDeleteProgram(program);
        glfwDestroyWindow(window);
        glfwTerminate();
        if (check)
            std::cout << "PASS: logic checks, 8 hidden OpenGL frames, non-background pixels\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        if (window)
            glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
}
// ACTIVE_BASE_END

/*
기능 T01 | 이동 | 3D
검색어: 위치 옮기기 T
하는 일: 상자 중심을 지정한 좌표로 옮깁니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END T01 R

// COPY_BEGIN T01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({2,1,0}), Yellow);
*/
// COPY_END T01 D

/*
바꿀 값: T의 x,y,z가 중심 위치입니다.
주의: 그리기에서 매번 T({2,1,0})를 쓰면 그 위치에 고정됩니다. 계속 움직이려면 상태를 갱신합니다.
같이 찾기: M01, I02
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
*/

/*
기능 T02 | 제자리 회전 | 3D
검색어: 자전 각도 R
하는 일: 상자의 중심을 유지하며 회전합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END T02 R

// COPY_BEGIN T02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({0,1,0}) * R(30, {0,1,0}), Blue);
*/
// COPY_END T02 D

/*
바꿀 값: 30=도 단위. {1,0,0}=X축, {0,1,0}=Y축, {0,0,1}=Z축.
주의: 행렬은 오른쪽부터 적용됩니다. T*R은 회전 후 배치입니다.
같이 찾기: T04, T08, A02
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
*/

/*
기능 T03 | 크기 변경 | 3D
검색어: 확대 축소 스케일 S
하는 일: 각 축을 다른 비율로 늘려 긴 판을 만듭니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END T03 R

// COPY_BEGIN T03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({0,1.5f,0}) * S({6,0.2f,0.8f}), Red);
*/
// COPY_END T03 D

/*
바꿀 값: 6=길이, 0.2=두께, 0.8=앞뒤 폭.
주의: 판만 늘려도 손잡이 위치는 자동으로 바뀌지 않습니다.
같이 찾기: D06, T04
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 T04 | 여러 부품 함께 회전 | 3D
검색어: 시소 손잡이 중심 고정 경첩 pivot tilt 묶어서 기울이기
하는 일: 이미 배치한 판과 손잡이를 같은 중심으로 회전합니다. 마지막 Box는 손잡이 기둥 하나입니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END T04 R

// COPY_BEGIN T04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
const glm::vec3 pivot(0,1.5f,0);
const float angle = 15.0f;
glm::mat4 tilt = T(pivot) * R(angle,{0,0,1}) * T(-pivot);
Box(T({0,0.7f,0}) * S({0.4f,1.4f,0.8f}), Yellow);
Box(tilt * T({0,1.5f,0}) * S({6,0.2f,0.8f}), Red);
Box(tilt * T({2,1.75f,0}) * S({0.1f,0.3f,0.1f}), Blue);
*/
// COPY_END T04 D

/*
바꿀 값: angle=공통 각도. pivot=고정할 중심. 함께 움직일 모든 기존 Box 행렬의 맨 앞에 tilt *를 붙입니다. 받침대에는 붙이지 않습니다.
주의: 기존 좌표를 유지합니다. 높이에서 pivot을 또 빼지 않습니다. 기존 기울기 회전과 중복하지 않고, 가로봉을 눕힌 R(90,{1,0,0})는 유지합니다.
같이 찾기: T02, T05, T08, A02
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
*/

/*
기능 T05 | 관절에 부품 붙이기 | 3D
검색어: 부모 자식 팔 다리 포신 피벗
하는 일: 관절을 기준으로 길이 1인 팔과 그 끝의 부품을 배치합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END T05 R

// COPY_BEGIN T05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 joint = T({0,2,0}) * R(30,{0,0,1});
Box(joint * T({0,-0.5f,0}) * S({0.2f,1,0.2f}), Blue);
Box(joint * T({0,-1.1f,0}) * S({0.4f,0.2f,0.4f}), Yellow);
*/
// COPY_END T05 D

/*
바꿀 값: joint의 T=관절 위치, R=관절 각도. 팔 중심은 관절에서 길이/2만큼 아래에 둡니다.
주의: T04는 기존 배치 좌표에 추가 회전합니다. T05는 처음부터 관절에 대한 상대 위치로 배치합니다. joint에 팔의 S를 포함하지 않습니다.
같이 찾기: T04, A02
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 T06 | 공전 | 3D
검색어: 행성 궤도 반지름
하는 일: 중심에서 거리 3인 궤도로 공전합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T06 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float orbitAngle = 0;
*/
// COPY_END T06 G

// COPY_BEGIN T06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
orbitAngle = 0;
*/
// COPY_END T06 R

// COPY_BEGIN T06 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
orbitAngle += 30.0f * dt;
*/
// COPY_END T06 U

// COPY_BEGIN T06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 orbit = T({0,0,0}) * R(orbitAngle,{0,1,0}) * T({3,0,0});
Sphere(orbit * S({0.5f,0.5f,0.5f}), Blue);
*/
// COPY_END T06 D

/*
바꿀 값: 30=도/초, T({3,0,0})의 3=공전 반경, 맨 앞 T=궤도 중심.
주의: 공전 행렬의 회전은 물체 방향에도 적용됩니다. 구는 대칭이라 방향 변화가 보이지 않습니다.
같이 찾기: T07, T02
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Sphere(model, color)
    1 · model: 위치·회전·크기 행렬. 기본 구는 원점 중심 반지름 1이므로 S({2,2,2})는 반지름 2입니다.
    2 · color: {r,g,b} 또는 Green 등의 색. 각 값 0~1입니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 T07 | 부모를 따라 도는 위성 | 3D
검색어: 달 행성 계층 공전
하는 일: 행성과 달을 그리며 달은 행성의 좌표계를 따라갑니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T07 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float planetAngle=0, moonAngle=0;
*/
// COPY_END T07 G

// COPY_BEGIN T07 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
planetAngle=moonAngle=0;
*/
// COPY_END T07 R

// COPY_BEGIN T07 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
planetAngle += 20*dt;
moonAngle += 60*dt;
*/
// COPY_END T07 U

// COPY_BEGIN T07 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 planet = R(planetAngle,{0,1,0}) * T({3,0,0});
glm::mat4 moon = planet * R(moonAngle,{0,1,0}) * T({1,0,0});
Sphere(planet * S({0.5f,0.5f,0.5f}), Blue);
Sphere(moon * S({0.2f,0.2f,0.2f}), Yellow);
*/
// COPY_END T07 D

/*
바꿀 값: 20=행성 공전 속도, 60=부모 기준 달 공전 속도, 3=행성 거리, 1=달 거리.
주의: planet에 행성 크기 S를 넣지 않습니다. 넣으면 달의 거리와 크기도 함께 바뀝니다.
같이 찾기: T06, T05
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Sphere(model, color)
    1 · model: 위치·회전·크기 행렬. 기본 구는 원점 중심 반지름 1이므로 S({2,2,2})는 반지름 2입니다.
    2 · color: {r,g,b} 또는 Green 등의 색. 각 값 0~1입니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 T08 | 선택한 객체 축 회전·시작·정지 | 3D
검색어: 객체 골라서 선택 회전 X축 Y축 Z축 축 방향 중심 양 음 y Y Shift 속도 정지 그네 전체 회전
하는 일: 그리기 코드에서 turn *를 붙인 객체만 같은 축과 중심으로 회전합니다. 예제는 빨간 판과 파란 부품이 함께 회전하고 바닥과 초록 상자는 고정됩니다. y로 양의 방향, Shift+y로 음의 방향 회전을 시작하며 s로 현재 각도에서 멈춥니다. 키를 놓아도 계속 회전합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN T08 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float turnAngle=0, turnSpeed=0;
const float turnRate=30.0f; // 회전 속도: 도/초
glm::vec3 turnAxis(0,1,0); // X={1,0,0}, Y={0,1,0}, Z={0,0,1}
glm::vec3 turnPivot(0,1,0); // 회전축이 지나는 중심 위치
*/
// COPY_END T08 G

// COPY_BEGIN T08 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
turnAngle=turnSpeed=0;
*/
// COPY_END T08 R

// COPY_BEGIN T08 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if (action==GLFW_PRESS) {
    if (key==GLFW_KEY_Y)
        turnSpeed=(mods & GLFW_MOD_SHIFT) ? -turnRate : turnRate;
    if (key==GLFW_KEY_S) turnSpeed=0;
}
*/
// COPY_END T08 K

// COPY_BEGIN T08 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
turnAngle += turnSpeed * dt;
*/
// COPY_END T08 U

// COPY_BEGIN T08 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 turn=T(turnPivot)*R(turnAngle,turnAxis)*T(-turnPivot);
Ground();
// 고정할 객체: 기존 행렬만 사용
Box(T({3,0.25f,0})*S({0.5f,0.5f,0.5f}),Green);
// 회전할 객체: 기존 행렬의 맨 앞에 turn * 추가
Box(turn*T({0,1,0})*S({2,0.2f,0.8f}),Red);
Box(turn*T({0.7f,1.4f,0})*S({0.2f,0.6f,0.2f}),Blue);
*/
// COPY_END T08 D

/*
바꿀 값: turnAxis={1,0,0}이면 X축, {0,1,0}이면 Y축, {0,0,1}이면 Z축입니다. turnPivot은 회전축이 지나는 장면 좌표 {x,y,z}입니다. turnRate는 도/초이며 클수록 빨라집니다. turnAngle은 현재 각도, turnSpeed는 부호가 있는 속도입니다. 원하는 기존 Box/Sphere/Primitive의 모델 행렬 맨 앞에 turn *를 붙여 대상을 고릅니다. Y축만 원점 중심으로 돌리려면 turnAxis={0,1,0}, turnPivot={0,0,0}으로 설정합니다.
주의: turnAxis에 {0,0,0}을 넣지 않습니다. 이 기능은 선택한 객체를 하나의 공통 축으로 회전합니다. 각 객체의 제자리 회전은 T02입니다. 다른 기울기와 합칠 때는 turn * tilt * 기존모델 순서입니다. tilt에 turn을 이미 포함했다면 다시 곱하지 않습니다. S키로 다른 애니메이션도 멈추려면 그 실행 상태도 함께 끕니다. 키 입력은 기존 OnKey에 합치고, turnAngle 갱신은 OnUpdate에 한 번만 넣습니다.
같이 찾기: T02, T04, I01, A02
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Ground()
    없음: base에 정해진 바닥을 그립니다. 크기·위치를 인자로 받지 않으므로 바닥을 직접 조절하려면 D06의 Box를 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
*/

/*
기능 X01 | 시소 판·손잡이 함께 기울이기와 전체 회전 | 3D
검색어: 시소 판·손잡이 함께 기울이기와 전체 회전
하는 일: A/D로 판과 손잡이만 기울이고, Y/Shift+Y로 받침대까지 함께 회전합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN X01 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float seesawAngle=0, assemblyAngle=0;
*/
// COPY_END X01 G

// COPY_BEGIN X01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false; seesawAngle=0; assemblyAngle=0;
*/
// COPY_END X01 R

// COPY_BEGIN X01 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS || action==GLFW_REPEAT) {
    if(key==GLFW_KEY_A) seesawAngle=std::clamp(seesawAngle+5.0f,-30.0f,30.0f);
    if(key==GLFW_KEY_D) seesawAngle=std::clamp(seesawAngle-5.0f,-30.0f,30.0f);
    if(key==GLFW_KEY_Y) assemblyAngle+=(mods&GLFW_MOD_SHIFT) ? -5.0f : 5.0f;
}
*/
// COPY_END X01 K

// COPY_BEGIN X01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X01 D

/*
바꿀 값: seesawAngle=판 기울기, assemblyAngle=전체 Y축 각도, pivot=판의 회전 중심. S의 세 값은 전체 가로·높이·깊이입니다.
주의: 고정 바닥에는 whole/tilt를 붙이지 않습니다. 받침대에는 whole만, 판·손잡이에는 whole*tilt를 한 번씩 붙입니다. 자동 왕복은 A02의 waveAngle을 seesawAngle 대신 사용합니다.
인자 설명: 위의 바꿀 값과 공통 변환 공식을 참고합니다.
*/

/*
기능 X02 | 팔 끝 위치 따라가기·손 수평 유지·선택 이동 | 3D
검색어: 팔 끝 위치 따라가기·손 수평 유지·선택 이동
하는 일: 1차 저울형 크레인에서 나온 계층 변환 조합입니다. 1/2, 3/4는 각 팔 시작/수직 복귀, L/R은 선택, →/←는 안쪽/바깥쪽 한 칸입니다. 5/6을 누르는 동안 기둥이 돌고 팔이 벌어집니다. 놓으면 기둥은 멈추고 팔이 오므라듭니다. +/-는 카메라 Z 이동, O는 카메라 공전, S는 초기화, Q는 종료입니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN X02 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X02 G

// COPY_BEGIN X02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X02 R

// COPY_BEGIN X02 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X02 K

// COPY_BEGIN X02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
int positive=glfwGetKey(window,GLFW_KEY_5)==GLFW_PRESS ? 1 : 0;
int negative=glfwGetKey(window,GLFW_KEY_6)==GLFW_PRESS ? 1 : 0;
UpdateCraneMotion(dt,positive-negative);
if(craneCameraOrbit)
    eye=target+glm::vec3(R(40.0f*dt,{0,1,0})*glm::vec4(eye-target,0));
*/
// COPY_END X02 U

// COPY_BEGIN X02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X02 D

/*
바꿀 값: cranePivotY는 위 몸체 중심 높이, craneBeamHeight는 위 몸체의 두께, craneArmLength는 팔 길이입니다. craneStepX는 이동 한 칸입니다. 다섯 칸을 이동해도 중심을 넘지 않게 값을 정합니다. craneToggleRotation을 true로 바꾸면 5/6의 회전은 같은 키로 정지합니다. 팔이 벌어지는 시간은 실제 키를 누른 시간에 따릅니다.
주의: 도형은 제출 코드의 몸체 높이 2.3, 두께 0.2, 팔 길이 1.0을 사용합니다. 초기 팔 관절은 몸체 아랫면 y=2.2입니다. 두 팔은 각자의 motion을 읽고, 손에는 팔의 끝점과 전체 Y축 회전만 전달합니다. Q/S/O를 다른 기능과 합칠 때 키 역할을 확인하세요.
같이 찾기: A09, T05, T08, I02, P04
인자 설명:
  CraneArmFrame(index)
    index: 0은 왼쪽 팔, 1은 오른쪽 팔입니다. 반환값은 길이 배율을 곱하기 전 팔의 관절 행렬입니다.
  CraneHandFrame(armFrame)
    armFrame: CraneArmFrame이 만든 행렬입니다. 팔의 아랫면 위치를 구한 뒤 Y축 방향만 적용합니다.
  UpdateCraneMotion(dt, heldDirection)
    dt: 지난 프레임부터 흐른 시간(초)입니다.
    heldDirection: 5만 누르면 +1, 6만 누르면 -1, 두 값이 같으면 0입니다. 토글 모드에서는 craneYawCommand가 회전 방향을 정합니다.
*/

/*
기능 X03 | 그네 진자·전체 Y축 회전·가까워지면 크기 축소 | 3D
검색어: 그네 진자·전체 Y축 회전·가까워지면 크기 축소
하는 일: 작년도 그네에서 나온 조합입니다. 먼저 기능 D11의 G 한 칸을 전역에 넣고 X03을 붙입니다. P는 진자 시작, S는 현재 각도에서 두 애니메이션 정지, Y/Shift+Y는 전체 회전 방향입니다. +/-는 진폭을 10도씩 바꿉니다. F5로 초기화합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN X03 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X03 G

// COPY_BEGIN X03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false;
swingTime=swingYaw=swingYawSpeed=0;
swingAmplitude=30;
swingPlaying=false;
*/
// COPY_END X03 R

// COPY_BEGIN X03 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X03 K

// COPY_BEGIN X03 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
if(swingPlaying) swingTime+=dt;
swingYaw+=swingYawSpeed*dt;
*/
// COPY_END X03 U

// COPY_BEGIN X03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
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
*/
// COPY_END X03 D

/*
바꿀 값: swingAmplitude=한쪽 최대각(초기 30도, 범위 10~180도), sin 안의 2.0=라디안/초, swingNear/Far=최소/원래 크기에 도달하는 거리, swingBoxMin/Full=작아졌을 때/원래 한 변 길이입니다. 줄 길이를 바꾸면 좌석 위치와 줄의 중심/길이를 함께 조정합니다.
주의: 바닥과 작은 상자에는 whole을 곱하지 않습니다. 거리를 계산할 때 좌석의 현재 월드 위치와 작은 상자의 고정 기준점을 이용합니다. swingFar는 swingNear보다 커야 합니다. 크기가 달라질 때 상자 중심을 새 크기의 절반으로 맞춥니다. 기본 sin은 수직에서 출발합니다. 처음부터 최대 기울기를 원하면 cos를 사용합니다.
같이 찾기: D11, T04, T08, A02, A04
인자 설명:
  SwingFloorBoxSize(frame)
    frame: SwingFrame의 진자·전체 회전 행렬입니다. 이 행렬로 좌석 중심을 월드 좌표로 바꿉니다. 반환값은 작은 육면체의 한 변 길이입니다.
*/

/*
기능 A01 | 일정 시간마다 실행 | 3D
검색어: 타이머 주기 누적
하는 일: 1초마다 상태를 바꿉니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A01 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float timerElapsed=0;
bool timerBlue=false;
*/
// COPY_END A01 G

// COPY_BEGIN A01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
timerElapsed=0; timerBlue=false;
*/
// COPY_END A01 R

// COPY_BEGIN A01 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
timerElapsed += dt;
while(timerElapsed>=1.0f) { timerElapsed-=1.0f; timerBlue=!timerBlue; }
*/
// COPY_END A01 U

// COPY_BEGIN A01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(glm::mat4(1),timerBlue ? Blue : Yellow);
*/
// COPY_END A01 D

/*
바꿀 값: 1.0=주기(초). while 안의 코드를 도형 생성·색 변경 등의 동작으로 바꿉니다.
주의: 주기는 0보다 커야 합니다. 0으로 초기화하는 대신 주기를 빼서 남은 시간을 보존합니다.
같이 찾기: I01
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 A02 | 부드러운 왕복 각도 | 3D
검색어: 시소 흔들기 팔 다리 사인 진동
하는 일: 각도를 -25도부터 +25도까지 부드럽게 왕복시킵니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A02 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float waveTime=0, waveAngle=0;
*/
// COPY_END A02 G

// COPY_BEGIN A02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
waveTime=waveAngle=0;
*/
// COPY_END A02 R

// COPY_BEGIN A02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
waveTime+=dt;
waveAngle=25.0f*std::sin(waveTime*2.0f);
*/
// COPY_END A02 U

// COPY_BEGIN A02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({0,1.5f,0})*R(waveAngle,{0,0,1})*S({6,0.2f,0.8f}),Red);
*/
// COPY_END A02 D

/*
바꿀 값: 25=최대 기울기, 2=사인 함수의 각속도(라디안/초). 주기는 약 2π/2초입니다.
주의: 시소 손잡이까지 움직이려면 T04의 angle 대신 waveAngle을 사용합니다. 반대쪽 팔다리는 각도 앞에 -를 붙입니다.
같이 찾기: T04, T05
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::sin(radians)
    1 · radians: 라디안 단위 각도. time*speed라면 time은 초, speed는 라디안/초입니다. 결과 범위는 -1~1입니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 A03 | 정해진 시간 동안 보간 | 3D
검색어: 목표 이동 자리 교환 progress mix
하는 일: 시작점에서 끝점까지 2초 동안 이동합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A03 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float moveProgress=0;
*/
// COPY_END A03 G

// COPY_BEGIN A03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
moveProgress=0;
*/
// COPY_END A03 R

// COPY_BEGIN A03 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
moveProgress=std::min(1.0f,moveProgress+dt/2.0f);
*/
// COPY_END A03 U

// COPY_BEGIN A03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::vec3 p=glm::mix(glm::vec3(-3,0,0),glm::vec3(3,0,0),moveProgress);
Box(T(p),Yellow);
*/
// COPY_END A03 D

/*
바꿀 값: 2.0=소요 시간(양수), 두 vec3=시작과 끝. 자리 교환은 반대 방향 mix를 같은 progress로 계산합니다.
주의: 키로 시작할 때는 시작 위치를 그 순간 한 번 저장하고 progress를 0으로 만듭니다. 매 프레임 시작점을 현재 위치로 덮어쓰지 않습니다.
같이 찾기: A04, C02
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::min(a, b)
    1 · a: 비교할 첫 번째 값.
    2 · b: 비교할 두 번째 값. 더 작은 값을 반환합니다. 예: min(1.0f,progress)는 진행률의 상한을 1로 제한하지만 하한은 제한하지 않습니다.
  glm::mix(start, end, u)
    1 · start: 시작 값. 위치·색 같은 벡터 또는 크기 같은 숫자입니다.
    2 · end: 끝 값. start와 호환되는 형태·단위여야 합니다.
    3 · u: 단위 없는 보간 비율. 0=시작, 1=끝, 0.5=중간. 함수 자체가 0~1로 제한하지 않으므로 진행률 범위는 별도로 관리합니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
*/

/*
기능 A04 | 색·숫자 보간 | 3D
검색어: 색 변화 크기 중간값 glm mix
하는 일: 0~1 비율로 두 색이나 두 크기 사이 값을 계산합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END A04 R

// COPY_BEGIN A04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
float u=0.5f;
glm::vec3 color=glm::mix(Red,Blue,u);
float size=glm::mix(0.5f,1.5f,u);
Box(S({size,size,size}),color);
*/
// COPY_END A04 D

/*
바꿀 값: u=0은 시작값, 1은 끝값. 크기만 필요하면 size 계산만, 색만 필요하면 color 계산만 사용합니다.
주의: 이 코드는 고정 중간값입니다. 시간 변화는 A03의 progress 또는 0.5+0.5*sin(time*speed)를 u로 연결합니다.
같이 찾기: A02, A03
인자 설명:
  glm::mix(start, end, u)
    1 · start: 시작 값. 위치·색 같은 벡터 또는 크기 같은 숫자입니다.
    2 · end: 끝 값. start와 호환되는 형태·단위여야 합니다.
    3 · u: 단위 없는 보간 비율. 0=시작, 1=끝, 0.5=중간. 함수 자체가 0~1로 제한하지 않으므로 진행률 범위는 별도로 관리합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 A05 | 순서대로 움직이기 | 3D
검색어: 순차 애니메이션 면 펼치기
하는 일: 각 부품의 시작 시간을 다르게 두고 같은 동작을 순서대로 실행합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A05 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float sequenceTime=0;
*/
// COPY_END A05 G

// COPY_BEGIN A05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
sequenceTime=0;
*/
// COPY_END A05 R

// COPY_BEGIN A05 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
sequenceTime+=dt;
*/
// COPY_END A05 U

// COPY_BEGIN A05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for(int i=0;i<4;++i) {
    float u=std::clamp((sequenceTime-i*0.5f)/1.0f,0.0f,1.0f);
    Box(T({-3+i*2.0f,u*2,0})*S({0.5f,0.5f,0.5f}),Yellow);
}
*/
// COPY_END A05 D

/*
바꿀 값: 4=부품 수, 0.5=시작 간격(초), 1.0=각 동작의 시간. u*2를 R(u*90,축) 등에 연결하면 순차 회전입니다.
주의: 시작 간격을 0으로 두면 동시에 움직입니다. 각 부품의 회전 중심은 T04 또는 T05로 정합니다.
같이 찾기: T04, A03
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::clamp(value, low, high)
    1 · value: 범위를 제한할 값.
    2 · low: 포함되는 최솟값.
    3 · high: 포함되는 최댓값. low보다 작으면 안 됩니다. value와 같은 단위·호환되는 자료형을 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 A06 | 윗부분 고정한 문 회전·축소 | 3D
검색어: 문 열기 경첩 높이 줄이기
하는 일: 문 윗부분을 고정하고 회전하며 높이를 줄입니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A06 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::mat4 DoorModel(float u) {
    u=std::clamp(u,0.0f,1.0f);
    float height=4*(1-u);
    return T({0,4,0})*R(-90*u,{1,0,0})*T({0,-height/2,0})*S({3,height,0.1f});
}
*/
// COPY_END A06 G

// COPY_BEGIN A06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END A06 R

// COPY_BEGIN A06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(DoorModel(0.5f),Yellow);
*/
// COPY_END A06 D

/*
바꿀 값: u=닫힘 0~열림 1, 4=닫힌 높이와 경첩 높이, 3=너비, 90=최대 각도.
주의: 고정된 0.5 대신 A03의 progress를 넣으면 시간에 따라 열립니다. 크기가 줄어든 뒤 중심을 -height/2로 옮기는 순서를 유지합니다.
같이 찾기: T04, A03
인자 설명:
  DoorModel(u)
    1 · u: 열림 진행률. 0=닫힘, 0.5=중간, 1=완전히 열림. 함수가 0~1로 제한하고 문 행렬을 반환합니다. 시간이나 각도 자체가 아닙니다.
  std::clamp(value, low, high)
    1 · value: 범위를 제한할 값.
    2 · low: 포함되는 최솟값.
    3 · high: 포함되는 최댓값. low보다 작으면 안 됩니다. value와 같은 단위·호환되는 자료형을 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 A07 | 정점 보간으로 모양 변경 | 3D
검색어: 사각뿔 육면체 변형 morph
하는 일: 위쪽 네 정점을 한 꼭짓점에서 사각형으로 벌립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A07 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END A07 R

// COPY_BEGIN A07 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
float u=0.5f;
glm::vec3 b[]={{-1,0,1},{1,0,1},{1,0,-1},{-1,0,-1}}, top[4];
for(int i=0;i<4;++i) top[i]=glm::mix(glm::vec3(0,2,0),b[i]+glm::vec3(0,2,0),u);
for(int i=0;i<4;++i) {
    int j=(i+1)%4;
    Primitive(GL_TRIANGLE_FAN,{b[i],b[j],top[j],top[i]},glm::mat4(1),Blue);
}
Primitive(GL_TRIANGLE_FAN,{top[0],top[1],top[2],top[3]},glm::mat4(1),Yellow);
Primitive(GL_TRIANGLE_FAN,{b[3],b[2],b[1],b[0]},glm::mat4(1),Red);
*/
// COPY_END A07 D

/*
바꿀 값: u=0이면 사각뿔, 1이면 육면체. 2=높이. A03의 progress를 u에 연결하면 애니메이션입니다.
주의: 정점 수와 연결 순서를 유지하면서 좌표만 보간합니다.
같이 찾기: D08, A03
인자 설명:
  glm::mix(start, end, u)
    1 · start: 시작 값. 위치·색 같은 벡터 또는 크기 같은 숫자입니다.
    2 · end: 끝 값. start와 호환되는 형태·단위여야 합니다.
    3 · u: 단위 없는 보간 비율. 0=시작, 1=끝, 0.5=중간. 함수 자체가 0~1로 제한하지 않으므로 진행률 범위는 별도로 관리합니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 A08 | 바닥 열기와 아래로 낙하 | 3D
검색어: 방 바닥 문 경첩 열림 중력 떨어짐 실습21
하는 일: O로 바닥을 왼쪽 모서리 중심으로 아래로 열고 닫습니다. 5도를 넘겨 열면 상자가 아래로 떨어집니다. 떨어지기 시작한 상자는 바닥을 닫아도 계속 낙하하며 F5로 복원합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A08 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
bool hatchOpen=false,hatchFalling=false;
float hatchAngle=0,fallCenterY=0.3f,fallSpeed=0;
glm::mat4 HatchModel(float degrees) {
    return T({-3,0,0})*R(-degrees,{0,0,1})*T({3,-0.1f,0})*S({6,0.2f,8});
}
*/
// COPY_END A08 G

// COPY_BEGIN A08 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
hatchOpen=hatchFalling=false;hatchAngle=fallSpeed=0;fallCenterY=0.3f;
*/
// COPY_END A08 R

// COPY_BEGIN A08 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_O && action==GLFW_PRESS) hatchOpen=!hatchOpen;
*/
// COPY_END A08 K

// COPY_BEGIN A08 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
float targetAngle=hatchOpen ? 90.0f : 0.0f;
hatchAngle+=std::clamp(targetAngle-hatchAngle,-90.0f*dt,90.0f*dt);
if(hatchAngle>5.0f) hatchFalling=true;
if(hatchFalling) {
    fallSpeed-=9.8f*dt;
    fallCenterY+=fallSpeed*dt;
}
*/
// COPY_END A08 U

// COPY_BEGIN A08 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(HatchModel(hatchAngle),Blue);
Box(T({0,fallCenterY,0})*S({0.6f,0.6f,0.6f}),Yellow);
*/
// COPY_END A08 D

/*
바꿀 값: HatchModel의 {-3,0,0}=왼쪽 위 경첩, {3,-0.1,0}=경첩에서 바닥 중심까지의 거리, {6,0.2,8}=바닥 크기입니다. 90은 최대 열림 각도와 초당 회전 속도입니다. 9.8은 중력, 0.3은 상자 반높이입니다.
주의: 열림 각도 5도를 기준으로 바닥 지지를 끄는 학습용 모형입니다. 움직이는 바닥 면과의 정밀 접촉·충돌은 계산하지 않습니다. 방에 넣을 때 D12의 floor=false로 고정 바닥을 생략하고 room * HatchModel(...)을 그립니다. 아래로 떨어진 물체에 C08/C09의 바닥 제한을 적용하면 낙하가 막힙니다.
같이 찾기: D12, C09, M08, A06, C04
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  HatchModel(degrees)
    1 · degrees: 바닥의 열림 각도입니다. 예제는 0=닫힘, 90=수직으로 열린 상태입니다. {-3,0,0} 모서리가 고정되는 모델 행렬을 반환합니다.
  std::clamp(value, low, high)
    1 · value: 범위를 제한할 값.
    2 · low: 포함되는 최솟값.
    3 · high: 포함되는 최댓값. low보다 작으면 안 됩니다. value와 같은 단위·호환되는 자료형을 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 A09 | 두 부품 독립 왕복·시작·정지하면 원위치 | 3D
검색어: 두 부품 독립 왕복·시작·정지하면 원위치
하는 일: 1/2는 왼쪽, 3/4는 오른쪽 부품의 시작/정지입니다. 부품마다 시간과 실행 상태를 따로 둡니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN A09 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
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

PendulumMotion leftMotion, rightMotion;
*/
// COPY_END A09 G

// COPY_BEGIN A09 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false;
leftMotion=PendulumMotion{};
rightMotion=PendulumMotion{};
*/
// COPY_END A09 R

// COPY_BEGIN A09 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS) {
    if(key==GLFW_KEY_1) leftMotion.SetRunning(true);
    if(key==GLFW_KEY_2) leftMotion.SetRunning(false);
    if(key==GLFW_KEY_3) rightMotion.SetRunning(true);
    if(key==GLFW_KEY_4) rightMotion.SetRunning(false);
}
*/
// COPY_END A09 K

// COPY_BEGIN A09 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
leftMotion.Update(dt);
rightMotion.Update(dt);
*/
// COPY_END A09 U

// COPY_BEGIN A09 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
const float hingeY=2.2f, length=1.0f;
glm::mat4 left=T({-1.4f,hingeY,0})*R(leftMotion.Angle(60.0f,2.6f),{1,0,0});
glm::mat4 right=T({1.4f,hingeY,0})*R(rightMotion.Angle(60.0f,2.6f),{1,0,0});
Box(T({0,hingeY+0.1f,0})*S({3,0.2f,0.5f}),Blue);
Box(left*T({0,-length/2,0})*S({0.2f,length,0.2f}),Red);
Box(right*T({0,-length/2,0})*S({0.2f,length,0.2f}),Green);
*/
// COPY_END A09 D

/*
바꿀 값: 60은 한쪽 최대각(도), 2.6은 사인 함수의 각속도(라디안/초)입니다. hingeY는 부품 윗끝 높이, length는 부품 전체 길이입니다.
주의: 기존 코드에 연결할 때는 예제 D 대신 각 부품의 기존 모델에 Angle 결과를 사용합니다. X02에는 PendulumMotion이 포함되어 있습니다. 함께 사용할 때 구조체 정의는 전역에 한 번만 둡니다.
같이 찾기: A02, T05, X02
인자 설명:
  motion.SetRunning(start)
    start: true면 진행, false면 시간을 0초로 돌려 원래 각도로 복귀합니다.
  motion.Update(dt)
    dt: 지난 프레임에서 흐른 시간(초)입니다. 실행 중일 때만 누적됩니다.
  motion.Angle(amplitude, angularSpeed)
    amplitude: 왕복하는 한쪽 최대각(도)입니다.
    angularSpeed: 사인 함수의 각속도(라디안/초)입니다. 2.6이면 한 주기는 약 2.42초입니다.
*/

/*
기능 I01 | 키 한 번·켜기 끄기 | 3D
검색어: PRESS 토글 배경색 표시 숨김
하는 일: Space로 표시 여부를 바꾸고 C로 배경색을 바꿉니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I01 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
bool showBox = true;
*/
// COPY_END I01 G

// COPY_BEGIN I01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
showBox = true;
*/
// COPY_END I01 R

// COPY_BEGIN I01 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if (key==GLFW_KEY_SPACE && action==GLFW_PRESS) showBox = !showBox;
if (key==GLFW_KEY_C && action==GLFW_PRESS) background = Red;
*/
// COPY_END I01 K

// COPY_BEGIN I01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
if (showBox) Box(glm::mat4(1), Yellow);
*/
// COPY_END I01 D

/*
바꿀 값: GLFW_KEY_SPACE/C를 원하는 키로 바꾸고 showBox 대신 실행 상태를 토글할 수 있습니다.
주의: 토글은 GLFW_PRESS에서만 처리합니다. GLFW_REPEAT까지 처리하면 누르고 있는 동안 계속 뒤집힙니다.
같이 찾기: I02, A01
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 I02 | 키 누르는 동안 이동 | 3D
검색어: 방향키 연속 입력 속도
하는 일: 누르고 있는 동안 일정 속도로 이동합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I02 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec3 keyPosition(0);
*/
// COPY_END I02 G

// COPY_BEGIN I02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
keyPosition=glm::vec3(0);
*/
// COPY_END I02 R

// COPY_BEGIN I02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
if (glfwGetKey(window,GLFW_KEY_LEFT)==GLFW_PRESS) keyPosition.x -= 2*dt;
if (glfwGetKey(window,GLFW_KEY_RIGHT)==GLFW_PRESS) keyPosition.x += 2*dt;
*/
// COPY_END I02 U

// COPY_BEGIN I02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T(keyPosition), Blue);
*/
// COPY_END I02 D

/*
바꿀 값: 2=초당 이동 거리. x를 z로 바꾸면 앞뒤 이동입니다.
주의: 이 코드는 OnUpdate에 넣습니다. OnKey의 반복 입력 횟수에 의존하지 않습니다.
같이 찾기: M01, P02
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  glfwGetKey(window, key)
    1 · window: 키 상태를 확인할 GLFW 창 포인터. base가 만든 전역 window를 전달합니다.
    2 · key: 검사할 키 코드. GLFW_KEY_W 등. GLFW_PRESS가 반환되면 현재 눌려 있습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
*/

/*
기능 I03 | 클릭 위치에 생성 | 2D
검색어: 마우스 추가 개수 제한 사분면
하는 일: 클릭한 논리 좌표에 사각형을 최대 5개 생성합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I03 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
std::vector<glm::vec2> clickItems;
*/
// COPY_END I03 G

// COPY_BEGIN I03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
clickItems.clear();
*/
// COPY_END I03 R

// COPY_BEGIN I03 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS && clickItems.size()<5)
    clickItems.push_back({mouseX,mouseY});
*/
// COPY_END I03 M

// COPY_BEGIN I03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for (auto p:clickItems) Rect(p,{60,40},Yellow);
*/
// COPY_END I03 D

/*
바꿀 값: 5=최대 개수, 60/40=너비/높이. 사분면은 x<400, y<300 비교로 나눕니다.
주의: mouseX/mouseY는 이미 800×600 논리 좌표입니다. 사분면별 제한은 각 영역에 속한 기존 항목 수를 세어 같은 조건에 사용합니다. 3D 바닥에 육면체를 만들 때는 I06을 사용합니다.
같이 찾기: I05, I06, C06
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  items.push_back(value)
    1 · value: 배열 끝에 추가할 항목 하나. clickItems에는 중심 {x,y}, floorBoxes에는 3D 중심 {x,y,z}, fragments에는 {중심,속도}를 넣습니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 I04 | 드래그 | 2D
검색어: 마우스 이동 오프셋 잡기 놓기
하는 일: 누른 지점과 중심 사이 간격을 보존하며 사각형을 끕니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / C=OnCursor 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I04 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec2 dragCenter(400,300), dragOffset(0);
bool dragging=false;
*/
// COPY_END I04 G

// COPY_BEGIN I04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
dragCenter={400,300}; dragOffset={0,0}; dragging=false;
*/
// COPY_END I04 R

// COPY_BEGIN I04 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS &&
    HitRect(mouseX,mouseY,dragCenter,{160,80})) {
    dragging=true;
    dragOffset=dragCenter-glm::vec2(mouseX,mouseY);
}
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_RELEASE) dragging=false;
*/
// COPY_END I04 M

// COPY_BEGIN I04 C — OnCursor 내부; 아래 주석 안의 코드만 복사
/*
if (dragging) dragCenter=glm::vec2(mouseX,mouseY)+dragOffset;
*/
// COPY_END I04 C

// COPY_BEGIN I04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect(dragCenter,{160,80},Yellow);
*/
// COPY_END I04 D

/*
바꿀 값: 160,80을 그리기와 HitRect 양쪽에서 함께 바꿉니다.
주의: C03과 조합할 때 별도의 snapCenter를 만들지 말고 dragCenter를 스냅 대상으로 사용합니다.
같이 찾기: C01, C03, I05
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  OnCursor()
    없음: 마우스가 이동하면 base가 호출합니다. 현재 위치는 전역 mouseX/mouseY를 읽으며 800×600 논리 좌표입니다.
  HitRect(x, y, center, size)
    1 · x: 검사할 점의 X 좌표. 마우스 판정에서는 mouseX입니다.
    2 · y: 검사할 점의 Y 좌표. 마우스 판정에서는 mouseY입니다.
    3 · center: 검사 대상 사각형의 중심 {x,y}. 검사할 점의 좌표와 구분합니다.
    4 · size: 대상 사각형의 전체 너비·높이 {width,height}. 점이 내부 또는 경계에 있으면 true를 반환합니다.
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 I05 | 겹친 도형 중 맨 위 선택 | 2D
검색어: 객체 배열 인덱스 클릭 선택
하는 일: 나중에 그려진 사각형부터 검사해 한 개를 선택합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I05 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
std::vector<glm::vec2> selectItems={{300,300},{350,300},{400,300}};
int selected=-1;
*/
// COPY_END I05 G

// COPY_BEGIN I05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
selected=-1;
*/
// COPY_END I05 R

// COPY_BEGIN I05 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS) {
    selected=-1;
    for (int i=int(selectItems.size())-1; i>=0; --i)
        if (HitRect(mouseX,mouseY,selectItems[i],{100,80})) { selected=i; break; }
}
*/
// COPY_END I05 M

// COPY_BEGIN I05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for (int i=0; i<int(selectItems.size()); ++i)
    Rect(selectItems[i],{100,80},i==selected ? Red : Blue);
*/
// COPY_END I05 D

/*
바꿀 값: selectItems의 좌표·개수와 100,80 크기를 바꿉니다.
주의: selected가 -1이면 선택 없음입니다. 배열에 접근하기 전에 0 이상인지 확인합니다.
같이 찾기: I04, C01
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  HitRect(x, y, center, size)
    1 · x: 검사할 점의 X 좌표. 마우스 판정에서는 mouseX입니다.
    2 · y: 검사할 점의 Y 좌표. 마우스 판정에서는 mouseY입니다.
    3 · center: 검사 대상 사각형의 중심 {x,y}. 검사할 점의 좌표와 구분합니다.
    4 · size: 대상 사각형의 전체 너비·높이 {width,height}. 점이 내부 또는 경계에 있으면 true를 반환합니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 I06 | 클릭한 3D 바닥에 육면체 생성 | 3D
검색어: 마우스 클릭 위치 박스 상자 생성 바닥 3D 좌표 변환 광선 피킹 MouseToFloor
하는 일: 바닥 안을 왼쪽 클릭할 때마다 그 위치에 육면체 하나를 생성합니다. 화면의 클릭 방향과 수평 바닥이 만나는 3D 위치를 구해 저장합니다. 박스 아랫면은 floorY에 닿으며, F5로 모두 지웁니다. 원근·직교 투영 모두 지원합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / D=OnDraw 내부
*/

// COPY_BEGIN I06 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
std::vector<glm::vec3> floorBoxes; // 생성한 박스들의 중심 위치
const float boxSize=0.5f;         // 박스 한 변의 길이
const float floorY=0.0f;          // 바닥 윗면 높이
const float floorHalfSize=5.0f;   // 바닥 한쪽 길이: 전체 10 x 10

bool MouseToFloor(glm::vec3& hit) {
    int width,height;
    glfwGetFramebufferSize(window,&width,&height);
    if (width<=0 || height<=0 || mouseX<0 || mouseX>=CanvasWidth ||
        mouseY<0 || mouseY>=CanvasHeight) return false;
    // 클릭 시점의 카메라와 창 크기로 투영을 갱신
    SetView(0,0,width,height,eye,target,cameraUp,perspective);
    float x=2.0f*mouseX/CanvasWidth-1.0f;
    float y=1.0f-2.0f*mouseY/CanvasHeight;
    glm::mat4 inverse=glm::inverse(viewProjection);
    glm::vec4 nearPoint=inverse*glm::vec4(x,y,-1,1);
    glm::vec4 farPoint=inverse*glm::vec4(x,y,1,1);
    if (std::abs(nearPoint.w)<0.000001f || std::abs(farPoint.w)<0.000001f)
        return false;
    nearPoint/=nearPoint.w;
    farPoint/=farPoint.w;
    glm::vec3 start(nearPoint),direction(farPoint-nearPoint);
    if (std::abs(direction.y)<0.000001f) return false; // 바닥과 평행
    float t=(floorY-start.y)/direction.y;
    if (t<0 || t>1) return false; // 보이는 깊이 범위 밖
    hit=start+direction*t;
    return std::abs(hit.x)<=floorHalfSize && std::abs(hit.z)<=floorHalfSize;
}
*/
// COPY_END I06 G

// COPY_BEGIN I06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
floorBoxes.clear();
*/
// COPY_END I06 R

// COPY_BEGIN I06 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS) {
    glm::vec3 hit;
    if (MouseToFloor(hit))
        floorBoxes.push_back({hit.x,floorY+boxSize/2.0f,hit.z});
}
*/
// COPY_END I06 M

// COPY_BEGIN I06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
// 바닥 윗면을 floorY에 맞춤
Box(T({0,floorY-0.1f,0})*S({floorHalfSize*2,0.2f,floorHalfSize*2}),
    {0.3f,0.35f,0.4f});
for (auto p:floorBoxes)
    Box(T(p)*S({boxSize,boxSize,boxSize}),Yellow);
*/
// COPY_END I06 D

/*
바꿀 값: boxSize=박스 한 변 길이, floorY=바닥 윗면 높이, floorHalfSize=바닥 중심에서 한쪽 끝까지의 길이입니다. boxSize와 floorHalfSize는 양수로 설정합니다. 두 크기 값은 장면 좌표 단위입니다. Yellow를 바꾸면 박스 색이 바뀝니다. 개수 제한은 없으며 필요하면 OnMouse 조건에 floorBoxes.size()<원하는개수를 추가합니다. 박스 위치는 vec3에 저장하고 OnDraw의 T(p)로 배치합니다.
주의: 전역 칸의 MouseToFloor 함수까지 함께 복사합니다. mouseX/mouseY를 3D 좌표로 직접 사용하지 않습니다. 전체 창 하나의 base 카메라 기준이며 P05 화면 분할이나 별도 투영에는 해당 화면의 좌표·투영을 사용하도록 변환을 바꿔야 합니다. 바닥 밖·평행한 시선·카메라가 볼 수 없는 깊이는 무시합니다. 박스 중심의 X/Z가 바닥 안인지 검사하므로 가장자리 박스는 일부가 바깥으로 나올 수 있습니다. 같은 위치를 반복 클릭하면 겹칩니다. 물체 표면 선택·쌓기는 포함하지 않으며, 물체 위를 클릭해도 그 아래 방향의 바닥과 교차합니다.
같이 찾기: I03, D06, D10, D11, P01
인자 설명:
  MouseToFloor(hit)
    1 · hit (&): 결과를 받을 vec3 변수입니다. 성공 시 클릭 방향과 바닥이 만나는 {x,floorY,z}가 저장됩니다. true를 반환했을 때만 사용합니다. 창 밖·바닥 밖·평행한 시선 등에서는 false를 반환합니다.
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  glfwGetFramebufferSize(window, width, height)
    1 · window: base에서 만든 GLFW 창 포인터입니다.
    2 · width (&변수): 렌더링 영역의 가로 픽셀 수를 받을 int 변수의 주소입니다. 실제 코드는 &width를 전달합니다.
    3 · height (&변수): 렌더링 영역의 세로 픽셀 수를 받을 int 변수의 주소입니다. 최소화 등으로 크기가 0이면 생성하지 않습니다. 마우스 논리 좌표 크기와 구분합니다.
  SetView(x, y, width, height, from, at, up, usePerspective)
    1 · x: 뷰포트 왼쪽 아래 모서리의 X 좌표, 프레임버퍼 픽셀 단위.
    2 · y: 뷰포트 왼쪽 아래 모서리의 Y 좌표, 프레임버퍼 픽셀 단위. +Y가 위이며 2D 마우스 논리 좌표와 방향이 다릅니다.
    3 · width: 뷰포트 너비, 픽셀 단위. 0보다 커야 합니다.
    4 · height: 뷰포트 높이, 픽셀 단위. 0보다 커야 하며 width/height로 종횡비를 계산합니다.
    5 · from: 카메라 위치 {x,y,z}. 전체 화면 기본 설정에서는 eye입니다.
    6 · at: 바라보는 점 {x,y,z}. 방향 벡터가 아닌 위치이며 from과 같으면 안 됩니다. 기본 설정에서는 target입니다.
    7 · up: 화면 위쪽을 정할 방향 벡터. 보통 {0,1,0}, 바로 위에서 내려다볼 때는 {0,0,-1}. 0벡터 또는 시선과 평행한 벡터는 피합니다.
    8 · usePerspective: true=원근 투영, false=직교 투영. 현재 base의 원근 시야각은 45도이며 이 인자는 시야각 숫자가 아닙니다.
  glm::inverse(matrix)
    1 · matrix: 역행렬을 구할 행렬입니다. I06은 viewProjection의 역행렬로 화면 방향을 3D 공간으로 되돌립니다. 변환된 vec4를 w로 나누어 실제 좌표를 구합니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  glm::vec4(v3, w) / glm::vec4(x, y, z, w)
    1 · v3: xyz에 넣을 3D 위치 또는 방향 벡터.
    2 · w (v3, w 형태): 1=위치라 이동 행렬의 영향을 받음, 0=방향이라 이동의 영향을 받지 않음. 카메라 시선 회전에는 0을 씁니다.
    1 · x / 2 · y / 3 · z / 4 · w: 숫자 네 개를 전달하면 각 성분을 직접 설정합니다. I06의 화면 좌표에서는 z=-1이 가까운 면, z=1이 먼 면이며 w=1로 시작합니다.
  std::abs(value)
    1 · value: 절댓값을 구할 숫자. 음수 속도를 넣어도 크기는 양수로 나오므로 앞에 -를 붙여 방향을 지정할 수 있습니다.
  items.push_back(value)
    1 · value: 배열 끝에 추가할 항목 하나. clickItems에는 중심 {x,y}, floorBoxes에는 3D 중심 {x,y,z}, fragments에는 {중심,속도}를 넣습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 M01 | 일정 속도 이동 | 3D
검색어: 직선 위치 속도 dt
하는 일: 위치에 초당 속도와 경과 시간을 곱해 더합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M01 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec3 movePosition(0), moveVelocity(1,0,0);
*/
// COPY_END M01 G

// COPY_BEGIN M01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
movePosition={0,0,0};
*/
// COPY_END M01 R

// COPY_BEGIN M01 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
movePosition += moveVelocity * dt;
*/
// COPY_END M01 U

// COPY_BEGIN M01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T(movePosition), Yellow);
*/
// COPY_END M01 D

/*
바꿀 값: moveVelocity의 x,y,z=축별 초당 이동 거리.
주의: 같은 물체라면 I02의 keyPosition과 별개로 만들지 않고 한 위치 변수에 갱신을 합칩니다.
같이 찾기: I02, M07
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
*/

/*
기능 M02 | 경계에서 반사 | 2D
검색어: 벽 튕기기 바운스
하는 일: 중심을 경계에 보정하고 속도의 부호를 뒤집습니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M02 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec2 bounceCenter(400,300), bounceVelocity(150,100);
void ReflectAxis(float& p,float& v,float lo,float hi) {
    if(p>hi) { p=hi; v=-std::abs(v); }
    else if(p<lo) { p=lo; v=std::abs(v); }
}
*/
// COPY_END M02 G

// COPY_BEGIN M02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
bounceCenter={400,300}; bounceVelocity={150,100};
*/
// COPY_END M02 R

// COPY_BEGIN M02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
bounceCenter += bounceVelocity*dt;
ReflectAxis(bounceCenter.x,bounceVelocity.x,25,775);
ReflectAxis(bounceCenter.y,bounceVelocity.y,25,575);
*/
// COPY_END M02 U

// COPY_BEGIN M02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect(bounceCenter,{50,50},Yellow);
*/
// COPY_END M02 D

/*
바꿀 값: 150/100=속도. 25/775는 화면 폭에서 사각형 반너비를 고려한 중심의 범위입니다.
주의: 한 프레임의 경계 초과 거리는 버립니다. 크기를 바꾸면 중심의 최소·최대 범위도 바꿉니다.
같이 찾기: M01, C04
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  ReflectAxis(p, v, lo, hi)
    1 · p (&): 검사할 축의 현재 중심 좌표. 경계를 넘으면 원본 변수가 lo 또는 hi로 보정됩니다.
    2 · v (&): 그 축의 속도, 좌표 단위/초. 원본 속도의 부호가 공간 안쪽을 향하도록 바뀝니다.
    3 · lo: 중심의 최소 허용 좌표. 예: 너비 50 사각형의 왼쪽 경계는 25.
    4 · hi: 중심의 최대 허용 좌표. 예: 화면 폭 800에서 반너비 25를 빼면 775. lo보다 작으면 안 됩니다.
  std::abs(value)
    1 · value: 절댓값을 구할 숫자. 음수 속도를 넣어도 크기는 양수로 나오므로 앞에 -를 붙여 방향을 지정할 수 있습니다.
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 M03 | 지그재그 이동 | 2D
검색어: 왕복 경로 삼각파
하는 일: 좌우 왕복과 위아래 왕복을 합쳐 지그재그로 이동합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M03 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float zigTime=0;
glm::vec2 zigCenter(50,150);
*/
// COPY_END M03 G

// COPY_BEGIN M03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
zigTime=0; zigCenter={50,150};
*/
// COPY_END M03 R

// COPY_BEGIN M03 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
zigTime += dt;
float x=std::fmod(zigTime*120,1400.0f), y=std::fmod(zigTime,2.0f);
zigCenter={x<=700 ? 50+x : 1450-x, 150+300*(y<=1 ? y : 2-y)};
*/
// COPY_END M03 U

// COPY_BEGIN M03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect(zigCenter,{30,30},Yellow);
*/
// COPY_END M03 D

/*
바꿀 값: 120=가로 속도. y 식의 150=위쪽 시작, 300=상하 이동 폭.
주의: 경로를 추적하려면 매 프레임 위치를 배열에 넣고 D02의 GL_LINE_STRIP으로 그립니다. 배열 길이는 제한합니다.
같이 찾기: M04, D02
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::fmod(value, period)
    1 · value: 누적 시간 또는 거리.
    2 · period: 반복 주기 또는 전체 경로 길이. 0이면 안 되며 예제에서는 양수입니다. value가 음수이면 결과도 음수일 수 있어 CornerPath는 음수 결과를 보정합니다.
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 M04 | 나선 이동 | 2D
검색어: 소용돌이 반지름 증가
하는 일: 반지름을 키우면서 중심 주위를 회전합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M04 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float spiralTime=0;
glm::vec2 spiralCenter(400,300);
*/
// COPY_END M04 G

// COPY_BEGIN M04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
spiralTime=0; spiralCenter={400,300};
*/
// COPY_END M04 R

// COPY_BEGIN M04 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
spiralTime += dt;
float radius=std::min(200.0f,spiralTime*20.0f);
spiralCenter={400+radius*std::cos(spiralTime*3),300+radius*std::sin(spiralTime*3)};
*/
// COPY_END M04 U

// COPY_BEGIN M04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Circle(spiralCenter,12,Red);
*/
// COPY_END M04 D

/*
바꿀 값: 400/300=중심, 200=최대 반지름, 20=반지름 증가/초, 3=라디안/초.
주의: 최대 반지름 이후에는 원운동입니다. 여기의 sin/cos는 라디안이고 R은 도 단위입니다.
같이 찾기: T06, M07
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::min(a, b)
    1 · a: 비교할 첫 번째 값.
    2 · b: 비교할 두 번째 값. 더 작은 값을 반환합니다. 예: min(1.0f,progress)는 진행률의 상한을 1로 제한하지만 하한은 제한하지 않습니다.
  std::sin(radians)
    1 · radians: 라디안 단위 각도. time*speed라면 time은 초, speed는 라디안/초입니다. 결과 범위는 -1~1입니다.
  std::cos(radians)
    1 · radians: 라디안 단위 각도. 나선 예제에서 radius*cos(angle)은 중심으로부터의 X축 오프셋입니다. 결과 범위는 -1~1입니다.
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  Circle(center, radius, color, filled=true)
    1 · center: {x,y} 원의 중심. 2D 논리 화면 좌표입니다.
    2 · radius: 반지름. 60이면 지름은 120입니다. 양수로 지정합니다.
    3 · color: {r,g,b} 색, 각 값 0~1.
    4 · filled: true=채운 원, false=원 테두리. 생략하면 true입니다.
*/

/*
기능 M05 | 격자 이동과 장애물 | 2D
검색어: 행 열 칸 보드 경계
하는 일: 이동할 후보 칸을 검사한 뒤 실제 칸을 바꿉니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M05 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
int gridX=0, gridY=0;
*/
// COPY_END M05 G

// COPY_BEGIN M05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
gridX=gridY=0;
*/
// COPY_END M05 R

// COPY_BEGIN M05 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS) {
    int x=gridX,y=gridY;
    if(key==GLFW_KEY_LEFT) --x;
    if(key==GLFW_KEY_RIGHT) ++x;
    if(key==GLFW_KEY_UP) --y;
    if(key==GLFW_KEY_DOWN) ++y;
    bool blocked=(x==3 && y==2);
    if(x>=0 && x<8 && y>=0 && y<6 && !blocked) { gridX=x; gridY=y; }
}
*/
// COPY_END M05 K

// COPY_BEGIN M05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect({350,250},{90,90},Red);
Rect({gridX*100.0f+50,gridY*100.0f+50},{80,80},Yellow);
*/
// COPY_END M05 D

/*
바꿀 값: 8×6=칸 수, 100=칸 크기, (3,2)=장애물 칸.
주의: 판정 좌표는 칸 번호, 그리기 좌표는 픽셀입니다. blocked를 장애물 목록 검사로 확장할 수 있습니다.
같이 찾기: C02
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 M06 | 꺾인 경로와 일정 간격 배치 | 3D
검색어: 컨베이어 ㄱ자 경로 줄지어 이동
하는 일: 길이 6과 4인 두 구간의 경로에 상자를 같은 간격으로 놓습니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M06 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float pathDistance=0;
glm::mat4 CornerPath(float distance) {
    float s=std::fmod(distance,10.0f); if(s<0) s+=10;
    if(s<6) return T({-3+s,0.4f,-2});
    return T({3,0.4f,-2+(s-6)})*R(-90,{0,1,0});
}
*/
// COPY_END M06 G

// COPY_BEGIN M06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
pathDistance=0;
*/
// COPY_END M06 R

// COPY_BEGIN M06 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
pathDistance=std::fmod(pathDistance+1.5f*dt,10.0f);
*/
// COPY_END M06 U

// COPY_BEGIN M06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for(int i=0;i<5;++i)
    Box(CornerPath(pathDistance+i*2.0f)*S({0.8f,0.8f,0.8f}),Yellow);
*/
// COPY_END M06 D

/*
바꿀 값: 1.5=속도, 5=개수, 2=경로상의 간격. 전체 길이는 10입니다.
주의: 끝에서는 시작으로 순간 복귀합니다. 한 물체만 필요하면 반복문 대신 CornerPath(pathDistance)를 사용합니다.
같이 찾기: M01
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  CornerPath(distance)
    1 · distance: 경로를 따라 진행한 누적 거리. 각도나 x좌표가 아닙니다. 현재 경로 길이는 10이며 양수·음수 거리 모두 경로 안으로 순환시킵니다. 위치·방향 행렬을 반환합니다.
  std::fmod(value, period)
    1 · value: 누적 시간 또는 거리.
    2 · period: 반복 주기 또는 전체 경로 길이. 0이면 안 되며 예제에서는 양수입니다. value가 음수이면 결과도 음수일 수 있어 CornerPath는 음수 결과를 보정합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 M07 | 이동 방향 바라보기 | 2D
검색어: 방향 각도 atan2
하는 일: 기본적으로 +X를 보는 삼각형을 이동 방향으로 돌립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M07 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END M07 R

// COPY_BEGIN M07 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::vec2 direction(1,1);
float degrees=glm::degrees(std::atan2(direction.y,direction.x));
Primitive(GL_TRIANGLES, {{25,0,0},{-20,-15,0},{-20,15,0}},
          T({400,300,0})*R(degrees,{0,0,1}),Yellow);
*/
// COPY_END M07 D

/*
바꿀 값: direction을 현재 속도 또는 현재 위치-이전 위치로 바꿉니다.
주의: 방향 길이가 0이면 이전 각도를 유지합니다. 3D에서 +Z를 보는 모델의 Y축 각도는 degrees(atan2(dx,dz))입니다.
같이 찾기: M01, M03
인자 설명:
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  std::atan2(y, x)
    1 · y: 방향 벡터의 Y 성분. 일반 2D 방향 계산에서는 direction.y를 먼저 넣습니다.
    2 · x: 방향 벡터의 X 성분. 반환 각도는 라디안입니다. 3D의 +Z 정면 모델에 대한 Y축 회전에서는 atan2(dx,dz)를 사용합니다.
  glm::degrees(radians)
    1 · radians: 도 단위로 바꿀 라디안 값. atan2의 결과를 R에 전달하기 전에 사용합니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
*/

/*
기능 M08 | 기울어진 바닥에서 미끄러짐 | 3D
검색어: 방 기울기 경사 중력 낮은 쪽 실습21
하는 일: Q/E로 바닥의 Z축 기울기를 바꾸면 상자가 낮은 쪽으로 미끄러집니다. 바닥을 수평으로 되돌리면 속도가 서서히 줄어듭니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN M08 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float slopeAngle=0,slideX=0,slideSpeed=0;
*/
// COPY_END M08 G

// COPY_BEGIN M08 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
slopeAngle=slideX=slideSpeed=0;
*/
// COPY_END M08 R

// COPY_BEGIN M08 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS || action==GLFW_REPEAT) {
    if(key==GLFW_KEY_Q) slopeAngle=std::clamp(slopeAngle+5.0f,-45.0f,45.0f);
    if(key==GLFW_KEY_E) slopeAngle=std::clamp(slopeAngle-5.0f,-45.0f,45.0f);
}
*/
// COPY_END M08 K

// COPY_BEGIN M08 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
// 양의 Z축 기울기에서는 오른쪽이 높으므로 왼쪽으로 미끄러짐
slideSpeed += -6.0f*std::sin(glm::radians(slopeAngle))*dt;
slideSpeed *= std::exp(-1.5f*dt); // 마찰에 의한 감쇠
slideX += slideSpeed*dt;
if(slideX < -2.7f) { slideX=-2.7f;slideSpeed=0; }
if(slideX >  2.7f) { slideX= 2.7f;slideSpeed=0; }
*/
// COPY_END M08 U

// COPY_BEGIN M08 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 slope=R(slopeAngle,{0,0,1});
Box(slope*T({0,-0.1f,0})*S({6,0.2f,8}),Blue);
Box(slope*T({slideX,0.3f,0})*S({0.6f,0.6f,0.6f}),Yellow);
*/
// COPY_END M08 D

/*
바꿀 값: slopeAngle=도 단위 기울기, slideX=회전 전 방 좌표의 가로 위치, slideSpeed=초당 속도입니다. 6=경사 방향 중력 크기, 1.5=마찰 감쇠, 2.7=방 반너비 3에서 상자 반너비 0.3을 뺀 경계입니다. 각도 제한·방 크기·상자 크기를 함께 맞춥니다.
주의: 그리기에서 바닥과 상자에 같은 slope를 적용합니다. 양의 기울기 가속도는 -sin이므로 부호를 뒤집지 않습니다. 이 예제는 바닥에 붙어 X축으로 미끄러지는 단순 모형입니다. 공중 낙하는 A08/C04, 경계에서 반사는 C09로 별도 조합합니다.
같이 찾기: D12, C09, T08, A08
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::clamp(value, low, high)
    1 · value: 범위를 제한할 값.
    2 · low: 포함되는 최솟값.
    3 · high: 포함되는 최댓값. low보다 작으면 안 됩니다. value와 같은 단위·호환되는 자료형을 사용합니다.
  std::sin(radians)
    1 · radians: 라디안 단위 각도. time*speed라면 time은 초, speed는 라디안/초입니다. 결과 범위는 -1~1입니다.
  glm::radians(degrees)
    1 · degrees: 라디안으로 바꿀 도 단위 각도입니다. std::sin에 도 단위를 전달하기 전에 사용합니다. R 함수에는 도 단위를 그대로 전달합니다.
  std::exp(value)
    1 · value: 자연상수 e의 지수입니다. exp(-1.5*dt)는 프레임 시간에 따른 속도 감쇠 비율이며 1.5를 키우면 더 빨리 느려집니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 D01 | 점 | 2D
검색어: 정점 점 크기
하는 일: 화면의 한 위치를 점으로 표시합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END D01 R

// COPY_BEGIN D01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glPointSize(12.0f);
Primitive(GL_POINTS, {{400,300,0}}, glm::mat4(1), Yellow);
*/
// COPY_END D01 D

/*
바꿀 값: 400,300=위치, 12=점의 픽셀 크기, Yellow=색.
주의: 점 크기의 지원 범위는 그래픽 환경에 따라 다릅니다.
같이 찾기: D02
인자 설명:
  glPointSize(size)
    1 · size: 점의 픽셀 크기. 12.0f면 12픽셀 크기를 요청합니다. 0보다 커야 하며 지원 크기 범위는 환경에 따라 다릅니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D02 | 선·연결선·테두리 | 2D
검색어: 직선 선분 궤적 윤곽
하는 일: 두 점을 잇는 선분입니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END D02 R

// COPY_BEGIN D02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Primitive(GL_LINES, {{100,100,0},{600,400,0}}, glm::mat4(1), Blue);
*/
// COPY_END D02 D

/*
바꿀 값: 좌표 두 개를 바꿉니다. GL_LINE_STRIP은 여러 점을 순서대로 연결하고 GL_LINE_LOOP는 마지막과 처음도 연결합니다.
주의: GL_LINES는 두 정점씩 독립된 선을 만듭니다.
같이 찾기: D03
인자 설명:
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D03 | 삼각형 | 2D
검색어: 정점 채우기
하는 일: 정점 세 개로 삼각형을 그립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END D03 R

// COPY_BEGIN D03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Primitive(GL_TRIANGLES, {{400,150,0},{250,400,0},{550,400,0}},
          glm::mat4(1), Red);
*/
// COPY_END D03 D

/*
바꿀 값: 정점의 x,y와 마지막 색을 바꿉니다.
주의: 정점 세 개가 한 직선에 있으면 면이 보이지 않습니다.
같이 찾기: D02, D08
인자 설명:
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D04 | 사각형 | 2D
검색어: 직사각형 네모 크기 중심
하는 일: 중심 좌표와 전체 너비·높이를 받는 2D 사각형입니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END D04 R

// COPY_BEGIN D04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect({400,300}, {200,100}, Yellow);
*/
// COPY_END D04 D

/*
바꿀 값: 400,300=중심. 200,100=전체 너비·높이. 네 번째 인수 false를 추가하면 테두리입니다.
주의: 왼쪽 위 좌표가 아닌 중심 좌표입니다. 반너비를 전달하지 않습니다.
같이 찾기: C01, I04
인자 설명:
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 D05 | 원 | 2D
검색어: 동그라미 반지름
하는 일: 중심과 반지름으로 원을 그립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END D05 R

// COPY_BEGIN D05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Circle({400,300}, 60.0f, Blue);
*/
// COPY_END D05 D

/*
바꿀 값: 60=반지름이므로 지름은 120입니다. 네 번째 인수 false는 원 테두리입니다.
주의: 사각형의 전체 크기와 원의 반지름을 구분합니다.
같이 찾기: D04, D07
인자 설명:
  Circle(center, radius, color, filled=true)
    1 · center: {x,y} 원의 중심. 2D 논리 화면 좌표입니다.
    2 · radius: 반지름. 60이면 지름은 120입니다. 양수로 지정합니다.
    3 · color: {r,g,b} 색, 각 값 0~1.
    4 · filled: true=채운 원, false=원 테두리. 생략하면 true입니다.
*/

/*
기능 D06 | 육면체·바닥 | 3D
검색어: 상자 받침대 시소 판 크기
하는 일: 원점 중심 한 변 1인 상자를 늘리고 옮깁니다. 받침대·판·바닥을 같은 Box로 만듭니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D06 R

// COPY_BEGIN D06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({0,0.7f,0}) * S({0.4f,1.4f,0.8f}), Yellow);
*/
// COPY_END D06 D

/*
바꿀 값: S의 x,y,z=가로·높이·깊이. T의 y를 높이/2로 두면 아랫면이 y=0입니다. 바닥 예: T({0,-0.1f,0})*S({10,0.2f,10}).
주의: 한 번 호출하면 상자 하나입니다. 여러 개는 Box를 여러 번 호출합니다.
같이 찾기: T01, T03, T04
인자 설명:
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 D07 | 구 | 3D
검색어: 공 반지름
하는 일: 원점 중심 반지름 1인 구를 배치합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D07 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D07 R

// COPY_BEGIN D07 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Sphere(T({0,1,0}) * S({1,1,1}), Green);
*/
// COPY_END D07 D

/*
바꿀 값: S({2,2,2})는 반지름 2입니다. T의 y를 반지름으로 맞추면 바닥에 닿습니다.
주의: Box는 기본 한 변 1, Sphere는 기본 반지름 1입니다.
같이 찾기: D06
인자 설명:
  Sphere(model, color)
    1 · model: 위치·회전·크기 행렬. 기본 구는 원점 중심 반지름 1이므로 S({2,2,2})는 반지름 2입니다.
    2 · color: {r,g,b} 또는 Green 등의 색. 각 값 0~1입니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 D08 | 사각뿔 | 3D
검색어: 피라미드 꼭짓점 면
하는 일: 네 개의 삼각형 옆면과 사각형 밑면을 그립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D08 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D08 R

// COPY_BEGIN D08 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
const glm::vec3 b[] = {{-1,0,1},{1,0,1},{1,0,-1},{-1,0,-1}};
const glm::vec3 apex(0,2,0);
for (int i=0; i<4; ++i)
    Primitive(GL_TRIANGLES, {b[i],b[(i+1)%4],apex}, glm::mat4(1), Blue);
Primitive(GL_TRIANGLE_FAN, {b[3],b[2],b[1],b[0]}, glm::mat4(1), Yellow);
*/
// COPY_END D08 D

/*
바꿀 값: apex.y=높이. b의 x,z=밑면 모서리 위치.
주의: 면 하나만 회전하려면 해당 Primitive의 glm::mat4(1)을 회전 행렬로 바꿉니다.
같이 찾기: D09, T04, A07
인자 설명:
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D09 | 면 하나 그리기 | 3D
검색어: 면 선택 경첩 문 정점
하는 일: 문이나 육면체의 한 면처럼 네 정점을 따로 그립니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D09 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D09 R

// COPY_BEGIN D09 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Primitive(GL_TRIANGLE_FAN,
          {{-1,0,0},{1,0,0},{1,2,0},{-1,2,0}}, glm::mat4(1), Yellow);
*/
// COPY_END D09 D

/*
바꿀 값: 좌표 네 개가 면의 모양입니다. 특정 면만 보이게 하려면 그 면의 호출을 if 조건으로 감쌉니다.
주의: 정점은 면의 둘레 순서로 지정합니다. 면 선택 상태는 I01의 bool 패턴을 씁니다.
같이 찾기: I01, T04
인자 설명:
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D10 | 격자 바닥 | 3D
검색어: 격자무늬 격자무뉘 그리드 바닥 평면 칸 간격 GridFloor
하는 일: 원점 중심의 XZ 평면에 색이 있는 바닥과 격자선을 그립니다. 다른 모델과 무관하게 사용할 수 있습니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D10 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
void GridFloor(int halfCount=5, float spacing=1.0f, float floorY=0.0f,
               glm::vec3 floorColor={0.35f,0.35f,0.35f},
               glm::vec3 lineColor={0.7f,0.7f,0.7f})
{
    if (halfCount<1 || spacing<=0) return;
    float edge=halfCount*spacing;
    Box(T({0,floorY-0.1f,0})*S({edge*2,0.2f,edge*2}),floorColor);
    float lineY=floorY+0.01f;
    for (int i=-halfCount; i<=halfCount; ++i) {
        float p=i*spacing;
        Primitive(GL_LINES, {{-edge,lineY,p},{edge,lineY,p},
                             {p,lineY,-edge},{p,lineY,edge}},
                  glm::mat4(1),lineColor);
    }
}
*/
// COPY_END D10 G

// COPY_BEGIN D10 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D10 R

// COPY_BEGIN D10 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
GridFloor(5, 1.0f, 0.0f);
*/
// COPY_END D10 D

/*
바꿀 값: halfCount=한쪽 칸 수, spacing=한 칸 길이, floorY=바닥 윗면 높이. 기본값은 10×10칸, 전체 크기 10×10입니다. 네 번째·다섯 번째 인자를 추가하면 바닥색·선색도 바뀝니다.
주의: 전역에 GridFloor 함수를 한 번 넣고 OnDraw에서 호출합니다. 같은 위치의 기존 Ground() 호출은 교체합니다. OnUpdate에는 그리기를 넣지 않습니다. 선은 바닥보다 0.01 높게 그립니다. halfCount<1 또는 spacing<=0이면 아무것도 그리지 않습니다.
같이 찾기: D02, D06
인자 설명:
  GridFloor(halfCount=5, spacing=1, floorY=0, floorColor={0.35,0.35,0.35}, lineColor={0.7,0.7,0.7})
    1 · halfCount: 중심에서 한쪽 방향의 칸 수, 1 이상의 정수. 5이면 가로·세로 각각 10칸입니다. 늘리면 칸 수와 전체 크기가 함께 커집니다. 생략 시 5.
    2 · spacing: 한 칸의 길이, 0보다 큰 장면 좌표 단위. 늘리면 칸 수는 같고 바닥이 커집니다. 전체 한 변은 2*halfCount*spacing입니다. 생략 시 1.
    3 · floorY: 바닥 윗면의 Y 좌표. 0이면 발밑 높이 0인 물체가 닿는 바닥입니다. 음수도 가능하며 생략 시 0.
    4 · floorColor: 바닥의 {r,g,b} 색, 각 값 0~1. 생략 시 {0.35,0.35,0.35}. 바닥 면의 명암은 Box에서 적용됩니다.
    5 · lineColor: 격자선의 {r,g,b} 색, 각 값 0~1. 생략 시 {0.7,0.7,0.7}. 마지막 인자부터 생략할 수 있어 GridFloor()도 기본 설정으로 동작합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D11 | 체커 바닥 | 3D
검색어: 체커보드 체커바닥 채커 체크무늬 격자무늬 두 색 번갈아 지그재그 바둑판 타일 CheckerFloor
하는 일: XZ 평면을 정사각형 타일로 채우고 두 색을 가로·세로로 번갈아 배치합니다. 모양을 빠르게 확인하려면 첫 인자를 3으로 바꾸어 3×3칸으로 그립니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D11 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
void CheckerFloor(int count=10, float spacing=1.0f, float floorY=0.0f,
                  glm::vec3 colorA={0.2f,0.2f,0.2f},
                  glm::vec3 colorB={0.8f,0.8f,0.8f})
{
    if (count<1 || spacing<=0) return;
    float edge=count*spacing/2.0f;
    for (int z=0; z<count; ++z)
        for (int x=0; x<count; ++x) {
            float left=x*spacing-edge, back=z*spacing-edge;
            glm::vec3 color=(x+z)%2==0 ? colorA : colorB;
            Primitive(GL_TRIANGLE_FAN,
                      {{left,floorY,back},{left,floorY,back+spacing},
                       {left+spacing,floorY,back+spacing},{left+spacing,floorY,back}},
                      glm::mat4(1),color);
        }
}
*/
// COPY_END D11 G

// COPY_BEGIN D11 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D11 R

// COPY_BEGIN D11 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
CheckerFloor(10, 1.0f, 0.0f);
*/
// COPY_END D11 D

/*
바꿀 값: count=한 변의 전체 칸 수, spacing=한 칸 길이, floorY=바닥 높이. 네 번째·다섯 번째 인자 colorA/colorB가 번갈아 채워집니다. (x+z)%2가 색을 결정하므로 다음 줄의 시작 색도 바뀝니다.
주의: 전역에 CheckerFloor 함수를 한 번 넣고 OnDraw에서 호출합니다. 타일은 두께 없는 면이며 기존 바닥과 같은 높이에 겹쳐 그리지 않습니다. D10 GridFloor는 선 격자용으로 별도 유지됩니다. D10의 halfCount와 달리 count=3이면 전체가 3×3칸입니다.
같이 찾기: D10, D09
인자 설명:
  CheckerFloor(count=10, spacing=1, floorY=0, colorA={0.2,0.2,0.2}, colorB={0.8,0.8,0.8})
    1 · count: 한 변의 전체 칸 수, 1 이상의 정수. 3이면 3×3=9개 타일입니다. 홀수·짝수 모두 가능하며 생략 시 10. D10의 한쪽 칸 수 halfCount와 구분합니다.
    2 · spacing: 한 칸의 길이, 0보다 큰 장면 좌표 단위. 전체 한 변은 count*spacing이며 원점을 중심으로 배치합니다. 생략 시 1.
    3 · floorY: 모든 타일 면의 Y 좌표. 0이면 높이 0의 바닥, 음수는 아래쪽입니다. 생략 시 0.
    4 · colorA: 첫 번째 색 {r,g,b}, 각 값 0~1. x+z가 짝수인 칸을 채웁니다. 생략 시 진회색 {0.2,0.2,0.2}.
    5 · colorB: 두 번째 색 {r,g,b}, 각 값 0~1. x+z가 홀수인 칸을 채웁니다. 생략 시 연회색 {0.8,0.8,0.8}. 마지막 인자부터 생략할 수 있습니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 D12 | 방 만들기·앞면·천장·바닥 선택 | 3D
검색어: 방 공간 무대 벽 안쪽 면 컬링 Room 실습21 실습23
하는 일: 안쪽이 보이는 얇은 면으로 방을 만듭니다. 기본 크기는 가로 6·높이 6·깊이 8, 바닥 높이 0입니다. 앞면(+Z)을 생략하고 나머지 다섯 면을 그립니다. 그리기 전 컬링 설정은 호출 후 복원합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN D12 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
void DrawRoom(glm::mat4 parent,glm::vec3 low,glm::vec3 high,
              bool front=false,bool ceiling=true,bool floor=true) {
    if (low.x>=high.x || low.y>=high.y || low.z>=high.z) return;
    glm::vec3 p[]={{low.x,low.y,high.z},{high.x,low.y,high.z},
        {high.x,high.y,high.z},{low.x,high.y,high.z},
        {low.x,low.y,low.z},{high.x,low.y,low.z},
        {high.x,high.y,low.z},{low.x,high.y,low.z}};
    const int faces[6][4]={{0,1,2,3},{1,5,6,2},{5,4,7,6},
        {4,0,3,7},{3,2,6,7},{4,5,1,0}};
    const glm::vec3 colors[]={{0.6f,0.4f,0.4f},{0.3f,0.5f,0.7f},
        {0.4f,0.6f,0.5f},{0.6f,0.5f,0.3f},{0.5f,0.5f,0.6f},{0.35f,0.4f,0.45f}};
    // 방 안쪽만 보이게 한다. 바깥에서 가까운 벽 너머로 내부를 볼 수 있다.
    GLboolean wasCulling=glIsEnabled(GL_CULL_FACE);
    GLint oldFront,oldCull;
    glGetIntegerv(GL_FRONT_FACE,&oldFront);
    glGetIntegerv(GL_CULL_FACE_MODE,&oldCull);
    glEnable(GL_CULL_FACE);glFrontFace(GL_CCW);glCullFace(GL_BACK);
    for(int f=0;f<6;++f) {
        if ((f==0&&!front)||(f==4&&!ceiling)||(f==5&&!floor)) continue;
        Primitive(GL_TRIANGLE_FAN,{p[faces[f][3]],p[faces[f][2]],
            p[faces[f][1]],p[faces[f][0]]},parent,colors[f]);
    }
    glFrontFace(oldFront);glCullFace(oldCull);
    if (!wasCulling) glDisable(GL_CULL_FACE);
}
*/
// COPY_END D12 G

// COPY_BEGIN D12 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END D12 R

// COPY_BEGIN D12 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::mat4 room(1);
DrawRoom(room,{-3,0,-4},{3,6,4});
Box(room*T({0,0.5f,0}),Yellow);
*/
// COPY_END D12 D

/*
바꿀 값: low/high는 방 안쪽의 최소/최대 좌표이며 각 성분 low<high로 설정합니다. front/ceiling/floor는 각 면 표시 여부입니다. room은 방 전체의 부모 행렬입니다. 벽 색은 colors 배열의 앞·오른쪽·뒤·왼쪽·천장·바닥 순서로 바꿉니다.
주의: 이 함수는 그리기만 합니다. 충돌 경계는 C08/C09에 같은 low/high를 전달합니다. 면을 숨겨도 충돌은 자동으로 꺼지지 않습니다. 내부 물체에도 room *를 붙이고, 위치·충돌 계산은 회전 전 방 좌표로 유지합니다. 전체 크기는 high-low로 정하며 parent에 음수 배율을 넣으면 면 방향이 뒤집힙니다.
같이 찾기: C08, C09, C10, T08, A08
인자 설명:
  DrawRoom(parent, low, high, front=false, ceiling=true, floor=true)
    1 · parent: 방 전체의 이동·회전 행렬입니다. glm::mat4(1)은 기본 위치, room 행렬을 내부 물체에도 적용하면 함께 움직입니다.
    2 · low: 방 안쪽 X/Y/Z 최소 좌표입니다. {-3,0,-4}이면 왼쪽 -3, 바닥 0, 뒤쪽 -4입니다.
    3 · high: 방 안쪽 X/Y/Z 최대 좌표입니다. {3,6,4}이면 오른쪽 3, 천장 6, 앞쪽 4입니다. 전체 크기는 high-low입니다.
    4 · front: 앞면(+Z) 표시 여부입니다. 생략하면 false입니다. 충돌 경계를 해제하는 인자는 아닙니다.
    5 · ceiling: 천장 표시 여부입니다. 기본 true입니다.
    6 · floor: 바닥 표시 여부입니다. 기본 true입니다. A08의 여는 바닥을 붙일 때 false로 설정합니다.
  Primitive(mode, vertices, model, color)
    1 · mode: 정점을 연결하는 방식. GL_POINTS=점, GL_LINES=두 점씩 선, GL_LINE_STRIP=연속선, GL_LINE_LOOP=닫힌 선, GL_TRIANGLES=세 점씩 삼각형, GL_TRIANGLE_FAN=첫 점 기준 부채꼴.
    2 · vertices: {x,y,z} 정점들의 목록. 개수와 순서를 바꾸면 모양이 바뀝니다. 2D 예제의 z는 0이며 x/y는 논리 화면 좌표입니다.
    3 · model: 정점에 적용할 위치·회전·크기 행렬 하나. glm::mat4(1)은 모델 변형 없음입니다. 카메라·투영은 base가 별도로 적용합니다.
    4 · color: {r,g,b} 또는 Red/Blue 등의 색. 각 성분은 0~1, 예를 들어 {1,0,0}은 빨강입니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
*/

/*
기능 C01 | 점이 사각형 안인지 | 2D
검색어: 클릭 히트 판정 HitRect
하는 일: 현재 마우스가 사각형 안에 있으면 색을 바꿉니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END C01 R

// COPY_BEGIN C01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
bool inside=HitRect(mouseX,mouseY,{400,300},{200,100});
Rect({400,300},{200,100},inside ? Red : Blue);
*/
// COPY_END C01 D

/*
바꿀 값: 판정과 Rect에 같은 중심·전체 크기를 넣습니다.
주의: 그리기에서도 확인할 수 있지만 클릭 동작의 조건은 OnMouse에서 검사합니다.
같이 찾기: I04, I05
인자 설명:
  HitRect(x, y, center, size)
    1 · x: 검사할 점의 X 좌표. 마우스 판정에서는 mouseX입니다.
    2 · y: 검사할 점의 Y 좌표. 마우스 판정에서는 mouseY입니다.
    3 · center: 검사 대상 사각형의 중심 {x,y}. 검사할 점의 좌표와 구분합니다.
    4 · size: 대상 사각형의 전체 너비·높이 {width,height}. 점이 내부 또는 경계에 있으면 true를 반환합니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 C02 | 사각형끼리 겹치는지 | 2D
검색어: 충돌 AABB 접촉
하는 일: 축에 평행한 두 사각형의 겹침을 검사합니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
*/
// COPY_END C02 R

// COPY_BEGIN C02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
glm::vec2 a(350,300), b(mouseX,mouseY);
bool hit=OverlapRect(a,{100,100},b,{60,60});
Rect(a,{100,100},Blue);
Rect(b,{60,60},hit ? Red : Yellow);
*/
// COPY_END C02 D

/*
바꿀 값: a,b=중심. 두 크기는 각각 전체 너비·높이입니다.
주의: 닿는 경우도 true입니다. 회전한 사각형의 정확한 판정에는 그대로 사용할 수 없습니다.
같이 찾기: C06, M05
인자 설명:
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  OverlapRect(a, sizeA, b, sizeB)
    1 · a: 첫 번째 사각형의 중심 {x,y}.
    2 · sizeA: 첫 번째 사각형의 전체 너비·높이.
    3 · b: 두 번째 사각형의 중심 {x,y}.
    4 · sizeB: 두 번째 사각형의 전체 너비·높이. 두 사각형이 닿거나 겹치면 true를 반환합니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 C03 | 가까우면 붙이기 | 2D
검색어: 스냅 거리 자석 슬롯
하는 일: 마우스를 놓은 위치가 목표 중심에서 거리 45 이내면 목표점으로 맞춥니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C03 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec2 snapCenter(200,300);
*/
// COPY_END C03 G

// COPY_BEGIN C03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
snapCenter={200,300};
*/
// COPY_END C03 R

// COPY_BEGIN C03 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if(button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_RELEASE) {
    snapCenter={mouseX,mouseY};
    if(glm::length(snapCenter-glm::vec2(600,300))<=45) snapCenter={600,300};
}
*/
// COPY_END C03 M

// COPY_BEGIN C03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Rect({600,300},{100,100},Blue,false);
Rect(snapCenter,{80,80},Yellow);
*/
// COPY_END C03 D

/*
바꿀 값: 600/300=목표, 45=허용 거리. 드래그와 합칠 때 snapCenter 대신 실제 dragCenter를 검사합니다.
주의: 이 예제 자체는 놓은 위치로 순간 이동합니다. 드래그 조합에서는 snapCenter={mouseX,mouseY} 줄을 빼고 실제 도형 중심을 사용합니다.
같이 찾기: I04
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  glm::length(v)
    1 · v: 길이를 구할 벡터. 두 점 사이 거리에는 현재 위치-목표 위치를 넣습니다. 위치 자체를 넣으면 원점에서 그 위치까지의 거리입니다.
  glm::vec2(x, y) / glm::vec2(s)
    1 · x / 2 · y: 두 숫자를 전달하면 각 성분으로 저장합니다. 위치이면 좌표, 속도이면 축별 이동량/초입니다.
    1 · s (숫자 하나): 두 성분을 모두 같은 값으로 만듭니다. glm::vec2(0)은 {0,0}입니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 C04 | 점프와 바닥 착지 | 3D
검색어: 중력 수직 속도 낙하
하는 일: Space로 점프하고 중력으로 내려와 발밑 높이 0에 착지합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C04 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float jumpY=0, jumpVelocity=0;
*/
// COPY_END C04 G

// COPY_BEGIN C04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
jumpY=jumpVelocity=0;
*/
// COPY_END C04 R

// COPY_BEGIN C04 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_SPACE && action==GLFW_PRESS && jumpY<=0) jumpVelocity=6;
*/
// COPY_END C04 K

// COPY_BEGIN C04 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
jumpVelocity -= 9.8f*dt;
jumpY += jumpVelocity*dt;
if(jumpY<=0) { jumpY=0; jumpVelocity=0; }
*/
// COPY_END C04 U

// COPY_BEGIN C04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(T({0,jumpY+0.5f,0}),Yellow);
*/
// COPY_END C04 D

/*
바꿀 값: 6=초기 상승 속도, 9.8=중력, jumpY=발밑 높이. 상자 중심은 반높이 0.5만큼 더합니다.
주의: 공중에서 다시 점프하지 않도록 바닥 조건을 확인합니다. 로봇에는 Box의 위치 대신 모델 전체의 발밑 위치를 연결합니다.
같이 찾기: C05, T05
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  Ground()
    없음: base에 정해진 바닥을 그립니다. 크기·위치를 인자로 받지 않으므로 바닥을 직접 조절하려면 D06의 Box를 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
*/

/*
기능 C05 | 장애물 윗면 착지 | 3D
검색어: 발밑 이전 높이 낙하 통과
하는 일: 위에서 내려오며 윗면을 통과한 경우에만 착지합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C05 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec3 feet(0,3,0);
float fallVelocity=0;
bool LandOnTop(float previousY,glm::vec3& foot,float& vy,
               glm::vec3 center,glm::vec3 size,float radius) {
    float top=center.y+size.y/2;
    bool over=std::abs(foot.x-center.x)<=size.x/2+radius &&
              std::abs(foot.z-center.z)<=size.z/2+radius;
    if(vy<=0 && over && previousY>=top && foot.y<=top) {
        foot.y=top; vy=0; return true;
    }
    return false;
}
*/
// COPY_END C05 G

// COPY_BEGIN C05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
feet={0,3,0}; fallVelocity=0;
*/
// COPY_END C05 R

// COPY_BEGIN C05 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
float previousY=feet.y;
fallVelocity -= 9.8f*dt; feet.y += fallVelocity*dt;
LandOnTop(previousY,feet,fallVelocity,{0,0.5f,0},{2,1,2},0.5f);
if(feet.y<0) { feet.y=0; fallVelocity=0; }
*/
// COPY_END C05 U

// COPY_BEGIN C05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({0,0.5f,0})*S({2,1,2}),Blue);
Box(T(feet+glm::vec3(0,0.5f,0)),Yellow);
*/
// COPY_END C05 D

/*
바꿀 값: center/size=장애물 중심과 전체 크기. radius=발의 가로·깊이 반범위.
주의: 여러 장애물이 겹치면 이번 프레임에 통과한 윗면 중 가장 높은 곳을 고릅니다. 옆면 충돌과 수평 이동은 별도 기능입니다.
같이 찾기: C04, C02
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  LandOnTop(previousY, foot, vy, center, size, radius)
    1 · previousY: 이 프레임의 낙하 이동을 적용하기 전 발밑 Y 좌표. 물체 중심 높이가 아닙니다.
    2 · foot (&): 이동 후 발밑 위치 {x,y,z}. 착지하면 원본 foot.y가 장애물 윗면 높이로 바뀝니다.
    3 · vy (&): 수직 속도, 좌표 단위/초. 양수는 상승, 음수는 낙하이며 착지하면 원본 값이 0이 됩니다.
    4 · center: 장애물 상자의 중심 {x,y,z}. 윗면 좌표가 아닙니다.
    5 · size: 장애물 상자의 전체 크기 {가로,높이,깊이}. 윗면은 center.y + size.y/2입니다.
    6 · radius: 발의 X/Z축 반크기. 예제의 한 변 1인 상자는 0.5입니다. 원형 거리 판정이 아닌 축별 겹침 범위이며 착지 성공 시 true를 반환합니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  std::abs(value)
    1 · value: 절댓값을 구할 숫자. 음수 속도를 넣어도 크기는 양수로 나오므로 앞에 -를 붙여 방향을 지정할 수 있습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 C06 | 닿은 도형 지우기 | 2D
검색어: 삭제 지우개 충돌
하는 일: 클릭할 때 지우개 영역과 겹친 항목을 배열에서 제거합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C06 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
std::vector<glm::vec2> eraseItems={{200,300},{400,300},{600,300}};
*/
// COPY_END C06 G

// COPY_BEGIN C06 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
eraseItems={{200,300},{400,300},{600,300}};
*/
// COPY_END C06 R

// COPY_BEGIN C06 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if(button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS)
    eraseItems.erase(std::remove_if(eraseItems.begin(),eraseItems.end(),
        [](glm::vec2 p){return OverlapRect(p,{80,80},{mouseX,mouseY},{40,40});}),
        eraseItems.end());
*/
// COPY_END C06 M

// COPY_BEGIN C06 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for(auto p:eraseItems) Rect(p,{80,80},Blue);
Rect({mouseX,mouseY},{40,40},Yellow,false);
*/
// COPY_END C06 D

/*
바꿀 값: 80,80=도형 크기. 40,40=지우개 크기. 계속 지우려면 버튼 상태를 확인하며 갱신 함수에서 처리합니다.
주의: 반복 중 인덱스를 증가시키며 erase하면 항목을 건너뛸 수 있습니다. 여기서는 remove_if와 erase를 함께 씁니다.
같이 찾기: C02, I03
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  std::remove_if(first, last, predicate)
    1 · first: 검사할 범위의 시작 반복자. eraseItems.begin()입니다.
    2 · last: 검사 범위 마지막 다음 반복자. eraseItems.end()이며 이 위치는 검사하지 않습니다.
    3 · predicate: 항목 하나를 받아 제거 대상이면 true를 반환하는 함수/람다. 예제는 겹침 판정을 사용합니다. remove_if만으로 배열 길이는 줄지 않습니다.
  items.erase(first, last)
    1 · first: 실제로 지울 범위의 첫 반복자. 예제에서는 remove_if가 반환한 새 끝입니다.
    2 · last: 지울 범위의 마지막 다음 반복자. items.end()까지 지우면 배열 길이도 줄어듭니다.
  OverlapRect(a, sizeA, b, sizeB)
    1 · a: 첫 번째 사각형의 중심 {x,y}.
    2 · sizeA: 첫 번째 사각형의 전체 너비·높이.
    3 · b: 두 번째 사각형의 중심 {x,y}.
    4 · sizeB: 두 번째 사각형의 전체 너비·높이. 두 사각형이 닿거나 겹치면 true를 반환합니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 C07 | 도형을 조각으로 분할 | 2D
검색어: 쪼개기 파편 퍼지기
하는 일: 사각형을 클릭하면 네 조각으로 나눠 대각선 방향으로 이동시킵니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / M=OnMouse 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C07 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
struct Fragment { glm::vec2 center,velocity; };
std::vector<Fragment> fragments;
bool splitDone=false;
*/
// COPY_END C07 G

// COPY_BEGIN C07 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = true;
fragments.clear(); splitDone=false;
*/
// COPY_END C07 R

// COPY_BEGIN C07 M — OnMouse 내부; 아래 주석 안의 코드만 복사
/*
if(button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS && !splitDone &&
   HitRect(mouseX,mouseY,{400,300},{100,100})) {
    splitDone=true;
    for(int x:{-1,1}) for(int y:{-1,1})
        fragments.push_back({{400+x*25.0f,300+y*25.0f},{x*80.0f,y*80.0f}});
}
*/
// COPY_END C07 M

// COPY_BEGIN C07 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
for(auto& piece:fragments) piece.center += piece.velocity*dt;
*/
// COPY_END C07 U

// COPY_BEGIN C07 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
if(!splitDone) Rect({400,300},{100,100},Yellow);
for(auto piece:fragments) Rect(piece.center,{50,50},Blue);
*/
// COPY_END C07 D

/*
바꿀 값: 100=원본 한 변, 50=조각 한 변, 25=각 조각의 중심 오프셋, 80=축별 속도.
주의: 원본을 숨기는 splitDone과 조각 배열을 함께 관리합니다. 크기를 바꾸면 조각 크기와 오프셋도 맞춥니다.
같이 찾기: C06, M01
인자 설명:
  OnMouse(button, action)
    1 · button: 이벤트가 발생한 마우스 버튼. GLFW_MOUSE_BUTTON_LEFT=왼쪽 버튼.
    2 · action: GLFW_PRESS=누름, GLFW_RELEASE=놓음. 위치는 인자가 아니라 base가 갱신하는 mouseX/mouseY에서 읽습니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  HitRect(x, y, center, size)
    1 · x: 검사할 점의 X 좌표. 마우스 판정에서는 mouseX입니다.
    2 · y: 검사할 점의 Y 좌표. 마우스 판정에서는 mouseY입니다.
    3 · center: 검사 대상 사각형의 중심 {x,y}. 검사할 점의 좌표와 구분합니다.
    4 · size: 대상 사각형의 전체 너비·높이 {width,height}. 점이 내부 또는 경계에 있으면 true를 반환합니다.
  items.push_back(value)
    1 · value: 배열 끝에 추가할 항목 하나. clickItems에는 중심 {x,y}, floorBoxes에는 3D 중심 {x,y,z}, fragments에는 {중심,속도}를 넣습니다.
  Rect(center, size, color, filled=true)
    1 · center: {x,y} 중심 좌표. 왼쪽 위 모서리 좌표가 아닙니다. 2D에서는 +x가 오른쪽, +y가 아래입니다.
    2 · size: {width,height} 전체 너비·높이. {200,100}이면 중심에서 좌우 100, 위아래 50만큼 뻗습니다.
    3 · color: {r,g,b} 색, 각 값 0~1. Yellow 같은 준비된 색 변수도 가능합니다.
    4 · filled: true=면 채우기, false=테두리. 생략하면 true입니다.
*/

/*
기능 C08 | 방 밖으로 나가지 않게 이동 제한 | 3D
검색어: 방 벽 경계 막기 제한 크기 중심 반크기 WASD
하는 일: WASD로 상자를 움직이고 상자의 표면이 방 밖으로 나가지 않게 중심 위치를 보정합니다. 대각선 이동도 같은 속도입니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C08 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec3 roomPosition(0,0.5f,0),roomHalfSize(0.5f);
const glm::vec3 moveLow(-3,0,-4),moveHigh(3,6,4);
bool KeepInRoom(glm::vec3& center,glm::vec3 halfSize,glm::vec3 low,glm::vec3 high) {
    glm::vec3 lo=low+halfSize,hi=high-halfSize;
    for(int a=0;a<3;++a)
        if(halfSize[a]<0 || low[a]>=high[a] || lo[a]>hi[a]) return false;
    center=glm::clamp(center,lo,hi);
    return true;
}
*/
// COPY_END C08 G

// COPY_BEGIN C08 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
roomPosition={0,0.5f,0};
*/
// COPY_END C08 R

// COPY_BEGIN C08 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
glm::vec3 input(0);
if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS) input.x-=1;
if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS) input.x+=1;
if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS) input.z-=1;
if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS) input.z+=1;
if(glm::length(input)>0) roomPosition+=glm::normalize(input)*2.0f*dt;
KeepInRoom(roomPosition,roomHalfSize,moveLow,moveHigh);
*/
// COPY_END C08 U

// COPY_BEGIN C08 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T(roomPosition)*S(roomHalfSize*2.0f),Yellow);
*/
// COPY_END C08 D

/*
바꿀 값: moveLow/moveHigh는 방 안쪽 좌표입니다. roomHalfSize는 상자 전체 크기의 절반, roomPosition은 중심입니다. 2.0은 이동 속도입니다. D12의 방 경계와 같은 값을 사용합니다.
주의: KeepInRoom은 위치만 제한하며 속도는 바꾸지 않습니다. 로봇 좌표가 발밑이면 중심=발밑+{0,반높이,0}로 바꿔 검사한 뒤 되돌립니다. 통과 가능한 문·열린 바닥의 경계는 따로 제외해야 합니다. 물체가 방에 들어갈 수 없으면 false를 반환하고 위치를 바꾸지 않습니다.
같이 찾기: D12, C09, C10, C04, C05
인자 설명:
  KeepInRoom(center, halfSize, low, high)
    1 · center (&): 물체 중심 위치입니다. 방 안으로 보정한 결과가 원본에 저장됩니다. 설정이 유효하면 true, 크기가 들어갈 수 없으면 false입니다.
    2 · halfSize: 물체의 가로·높이·깊이 절반입니다. 전체 크기가 {1,2,1}이면 {0.5,1,0.5}입니다. 음수는 허용하지 않습니다.
    3 · low / 4 · high: 방 안쪽의 최소·최대 좌표입니다. 중심은 low+halfSize부터 high-halfSize 사이로 제한됩니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  glfwGetKey(window, key)
    1 · window: 키 상태를 확인할 GLFW 창 포인터. base가 만든 전역 window를 전달합니다.
    2 · key: 검사할 키 코드. GLFW_KEY_W 등. GLFW_PRESS가 반환되면 현재 눌려 있습니다.
  glm::clamp(value, low, high)
    1 · value: 제한할 벡터입니다. C08에서는 물체 중심입니다.
    2 · low / 3 · high: 각 성분별 하한·상한 벡터입니다. 각 하한은 상한 이하여야 합니다. 보정된 벡터를 반환하므로 원본 변수에 대입합니다.
  glm::length(v)
    1 · v: 길이를 구할 벡터. 두 점 사이 거리에는 현재 위치-목표 위치를 넣습니다. 위치 자체를 넣으면 원점에서 그 위치까지의 거리입니다.
  glm::normalize(v)
    1 · v: 방향을 유지하고 길이를 1로 만들 벡터. 길이가 0인 벡터는 넣지 않습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 C09 | 3D 방의 벽·바닥·천장에서 반사 | 3D
검색어: 공 구 바운스 방 튕기기 반지름 실습21
하는 일: 공이 방의 여섯 경계에 닿으면 해당 축의 속도만 반대로 바꿉니다. 반지름을 고려해 공 표면이 벽에 닿게 합니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C09 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
glm::vec3 ballPosition(0,2,0),ballVelocity(2,1.5f,1);
const float ballRadius=0.3f;
const glm::vec3 bounceLow(-3,0,-4),bounceHigh(3,6,4);
bool BounceInRoom(glm::vec3& center,glm::vec3& velocity,float radius,
                  glm::vec3 low,glm::vec3 high) {
    if(radius<=0) return false;
    glm::vec3 lo=low+glm::vec3(radius),hi=high-glm::vec3(radius);
    for(int a=0;a<3;++a) if(low[a]>=high[a] || lo[a]>=hi[a]) return false;
    for(int a=0;a<3;++a) {
        if(center[a]<lo[a]) { center[a]=lo[a];velocity[a]= std::abs(velocity[a]); }
        if(center[a]>hi[a]) { center[a]=hi[a];velocity[a]=-std::abs(velocity[a]); }
    }
    return true;
}
*/
// COPY_END C09 G

// COPY_BEGIN C09 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
ballPosition={0,2,0};ballVelocity={2,1.5f,1};
*/
// COPY_END C09 R

// COPY_BEGIN C09 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
ballPosition+=ballVelocity*dt;
BounceInRoom(ballPosition,ballVelocity,ballRadius,bounceLow,bounceHigh);
*/
// COPY_END C09 U

// COPY_BEGIN C09 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Sphere(T(ballPosition)*S(glm::vec3(ballRadius)),Yellow);
*/
// COPY_END C09 D

/*
바꿀 값: ballVelocity의 x/y/z가 각 축의 초당 이동량입니다. ballRadius는 그리기와 충돌에 함께 사용됩니다. 여러 공은 위치·속도를 struct와 vector에 저장하고 각 공에 BounceInRoom을 호출합니다.
주의: 초과 이동 거리는 버리고 중심을 경계에 보정하는 학습용 반사입니다. 매우 빠른 공의 정확한 충돌 시각 계산은 별도입니다. 바닥을 연 뒤에는 이 함수의 Y축 하한 반사를 그대로 호출하면 낙하가 막힙니다. A08처럼 바닥 지지를 해제하고, 필요한 벽만 별도로 검사합니다. 숨긴 앞면도 충돌 경계에는 포함됩니다.
같이 찾기: D12, C08, M08, A08
인자 설명:
  BounceInRoom(center, velocity, radius, low, high)
    1 · center (&): 공의 중심 위치입니다. 경계를 벗어나면 반지름을 고려해 원본 위치를 보정합니다.
    2 · velocity (&): 공의 X/Y/Z 초당 속도입니다. 충돌한 축의 부호를 방 안쪽으로 바꿉니다.
    3 · radius: 공의 반지름입니다. 양수이며 방의 모든 변 길이가 지름보다 커야 합니다. 유효하면 true, 잘못된 설정은 false를 반환합니다.
    4 · low / 5 · high: 방 안쪽 최소·최대 좌표입니다. 공을 그리는 Sphere 배율에도 같은 radius를 사용합니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  std::abs(value)
    1 · value: 절댓값을 구할 숫자. 음수 속도를 넣어도 크기는 양수로 나오므로 앞에 -를 붙여 방향을 지정할 수 있습니다.
  Sphere(model, color)
    1 · model: 위치·회전·크기 행렬. 기본 구는 원점 중심 반지름 1이므로 S({2,2,2})는 반지름 2입니다.
    2 · color: {r,g,b} 또는 Green 등의 색. 각 값 0~1입니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 C10 | 3D 장애물에 막히면 방향 바꾸기 | 3D
검색어: 방 로봇 걷기 장애물 옆면 충돌 AABB 실습23
하는 일: 상자가 자동으로 걷다가 방의 X/Z 경계나 장애물 옆면에 막히면 반대 방향으로 움직입니다. 서로 닿기만 한 면은 겹침으로 보지 않아 장애물 윗면 위에서 수평 이동할 수 있습니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN C10 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
struct RoomObstacle { glm::vec3 center,size; };
std::vector<RoomObstacle> roomObstacles={{{0,0.5f,0},{1,1,1}},{{1.5f,0.75f,-2},{1,1.5f,1}}};
glm::vec3 walkerCenter(-2,0.5f,0),walkerVelocity(1.4f,0,0);
const glm::vec3 walkerSize(0.6f,1,0.6f);
bool BoxOverlap3D(glm::vec3 a,glm::vec3 sizeA,glm::vec3 b,glm::vec3 sizeB) {
    glm::vec3 gap=glm::abs(a-b),limit=(sizeA+sizeB)/2.0f;
    return gap.x<limit.x && gap.y<limit.y && gap.z<limit.z;
}
*/
// COPY_END C10 G

// COPY_BEGIN C10 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
walkerCenter={-2,0.5f,0};walkerVelocity={1.4f,0,0};
*/
// COPY_END C10 R

// COPY_BEGIN C10 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
// 기본 속도에서 장애물을 건너뛰지 않도록 작은 시간 간격으로 검사
int steps=std::max(1,int(std::ceil(dt/0.005f)));
float stepTime=dt/steps;
for(int i=0;i<steps;++i) {
    glm::vec3 next=walkerCenter+walkerVelocity*stepTime;
    bool blocked=std::abs(next.x)>3-walkerSize.x/2 || std::abs(next.z)>4-walkerSize.z/2;
    for(auto obstacle:roomObstacles)
        if(BoxOverlap3D(next,walkerSize,obstacle.center,obstacle.size)) blocked=true;
    if(blocked) walkerVelocity=-walkerVelocity;
    else walkerCenter=next;
}
*/
// COPY_END C10 U

// COPY_BEGIN C10 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
for(auto obstacle:roomObstacles)
    Box(T(obstacle.center)*S(obstacle.size),Blue);
Box(T(walkerCenter)*S(walkerSize),Yellow);
*/
// COPY_END C10 D

/*
바꿀 값: roomObstacles의 center/size는 장애물 중심과 전체 크기입니다. walkerCenter도 몸 중심이며 walkerSize는 전체 크기입니다. walkerVelocity는 수평 속도입니다. 3/4는 방의 X/Z 반범위이며 D12와 맞춥니다.
주의: 단순 축 정렬 상자 충돌입니다. 별도로 회전한 장애물의 정밀 메시 충돌은 아닙니다. 0.005초 간격 검사는 기본 크기·속도를 위한 것이며 매우 빠른 이동이나 작은 물체에는 간격을 줄이거나 연속 충돌 검사를 사용합니다. 충돌 때 멈추려면 속도 반전 대신 속도를 0으로 만듭니다. 점프·착지는 C04/C05의 발밑 높이와 연결하고 중력을 중복 갱신하지 않습니다.
같이 찾기: D12, C08, C04, C05, M07
인자 설명:
  BoxOverlap3D(a, sizeA, b, sizeB)
    1 · a / 3 · b: 두 물체의 중심 위치입니다. 발밑 좌표라면 반높이를 더해서 중심으로 바꿉니다.
    2 · sizeA / 4 · sizeB: 두 물체의 전체 가로·높이·깊이입니다. 각 성분은 양수로 설정합니다. 세 축 모두 실제로 겹치면 true이며 면이 닿기만 하면 false입니다.
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  glm::abs(value)
    1 · value: 각 성분의 절댓값을 구할 벡터입니다. 충돌 검사에서는 두 중심의 좌표 차이를 축별 거리로 바꿉니다.
  std::max(a, b)
    1 · a / 2 · b: 비교할 같은 자료형의 두 값입니다. 더 큰 값을 반환합니다. max(1,steps)는 반복 횟수를 최소 1로 만듭니다.
  std::ceil(value)
    1 · value: 올림할 숫자입니다. dt/0.005를 올림해서 한 번의 충돌 검사 시간 간격이 0.005초 이하가 되게 합니다.
  std::abs(value)
    1 · value: 절댓값을 구할 숫자. 음수 속도를 넣어도 크기는 양수로 나오므로 앞에 -를 붙여 방향을 지정할 수 있습니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 P01 | 카메라 위치·투영 전환 | 3D
검색어: 시점 원근 직교 perspective
하는 일: base.cpp의 자동 카메라 설정을 이용하고 P로 원근/직교 투영을 전환합니다.
붙일 곳: R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN P01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
eye={6,5,9}; target={0,0,0}; cameraUp={0,1,0}; perspective=true;
*/
// COPY_END P01 R

// COPY_BEGIN P01 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_P && action==GLFW_PRESS) perspective=!perspective;
*/
// COPY_END P01 K

// COPY_BEGIN P01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(glm::mat4(1),Yellow);
*/
// COPY_END P01 D

/*
바꿀 값: eye=카메라 위치, target=바라보는 점, cameraUp=화면 위 방향. true=원근, false=직교입니다.
주의: OnDraw에서 SetView를 다시 호출하면 그 설정이 최종 적용됩니다. eye와 target은 서로 달라야 합니다.
같이 찾기: P02, P05
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 P02 | 카메라 앞뒤·옆 이동 | 3D
검색어: 시점 이동 WASD 카메라 기준
하는 일: 카메라 시선 방향으로 이동합니다. eye와 target에 같은 이동량을 더합니다.
붙일 곳: R=OnReset 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN P02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
eye={6,5,9}; target={0,0,0}; cameraUp={0,1,0};
*/
// COPY_END P02 R

// COPY_BEGIN P02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
glm::vec3 forward=glm::normalize(target-eye);
glm::vec3 right=glm::normalize(glm::cross(forward,cameraUp));
glm::vec3 step(0);
if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS) step+=forward*3.0f*dt;
if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS) step-=forward*3.0f*dt;
if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS) step+=right*3.0f*dt;
if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS) step-=right*3.0f*dt;
eye+=step; target+=step;
*/
// COPY_END P02 U

// COPY_BEGIN P02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(glm::mat4(1),Yellow);
*/
// COPY_END P02 D

/*
바꿀 값: 3=초당 속도. 지면 위 이동만 원하면 forward.y=0으로 만든 뒤 다시 정규화합니다.
주의: 시선과 cameraUp이 평행하면 right를 계산할 수 없습니다. 두 이동 키를 동시에 누르면 이 예제에서는 대각선이 더 빠릅니다.
같이 찾기: I02, P03
인자 설명:
  OnUpdate(dt)
    1 · dt: 직전 프레임 이후 흐른 시간, 초 단위. 속도×dt=이번 프레임 이동량입니다. base가 호출하므로 직접 상수로 넘겨 반복 호출하지 않습니다.
  glm::normalize(v)
    1 · v: 방향을 유지하고 길이를 1로 만들 벡터. 길이가 0인 벡터는 넣지 않습니다.
  glm::cross(a, b)
    1 · a: 첫 번째 3D 벡터. 카메라 예제에서는 forward입니다.
    2 · b: 두 번째 3D 벡터. 카메라 예제에서는 cameraUp입니다. 순서를 바꾸면 결과 방향이 반대이며 평행하면 결과가 0이 됩니다.
  glfwGetKey(window, key)
    1 · window: 키 상태를 확인할 GLFW 창 포인터. base가 만든 전역 window를 전달합니다.
    2 · key: 검사할 키 코드. GLFW_KEY_W 등. GLFW_PRESS가 반환되면 현재 눌려 있습니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  Ground()
    없음: base에 정해진 바닥을 그립니다. 크기·위치를 인자로 받지 않으므로 바닥을 직접 조절하려면 D06의 Box를 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 P03 | 카메라 제자리 회전 | 3D
검색어: 시선 자전 좌우 보기
하는 일: 카메라 위치를 고정하고 시선 방향만 돌립니다.
붙일 곳: R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN P03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
eye={0,2,8}; target={0,1,0}; cameraUp={0,1,0};
*/
// COPY_END P03 R

// COPY_BEGIN P03 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_Y && action==GLFW_PRESS) {
    float degrees=(mods&GLFW_MOD_SHIFT) ? -5.0f : 5.0f;
    target=eye+glm::vec3(R(degrees,{0,1,0})*glm::vec4(target-eye,0));
}
*/
// COPY_END P03 K

// COPY_BEGIN P03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(glm::mat4(1),Yellow);
*/
// COPY_END P03 D

/*
바꿀 값: Y=5도 회전, Shift+Y=반대. R의 축으로 회전 방향을 정합니다.
주의: vec4의 마지막 값 0은 방향 벡터입니다. 위아래 회전은 시선과 up의 평행 상태를 피하도록 각도를 제한합니다.
같이 찾기: P04, P01
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  glm::vec4(v3, w) / glm::vec4(x, y, z, w)
    1 · v3: xyz에 넣을 3D 위치 또는 방향 벡터.
    2 · w (v3, w 형태): 1=위치라 이동 행렬의 영향을 받음, 0=방향이라 이동의 영향을 받지 않음. 카메라 시선 회전에는 0을 씁니다.
    1 · x / 2 · y / 3 · z / 4 · w: 숫자 네 개를 전달하면 각 성분을 직접 설정합니다. I06의 화면 좌표에서는 z=-1이 가까운 면, z=1이 먼 면이며 w=1로 시작합니다.
  Ground()
    없음: base에 정해진 바닥을 그립니다. 크기·위치를 인자로 받지 않으므로 바닥을 직접 조절하려면 D06의 Box를 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 P04 | 카메라 공전 | 3D
검색어: 장면 주위 시점 궤도
하는 일: target을 고정하고 eye를 그 주위로 돌립니다.
붙일 곳: R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN P04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
eye={6,5,9}; target={0,0,0}; cameraUp={0,1,0};
*/
// COPY_END P04 R

// COPY_BEGIN P04 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_O && action==GLFW_PRESS) {
    float degrees=(mods&GLFW_MOD_SHIFT) ? -5.0f : 5.0f;
    eye=target+glm::vec3(R(degrees,{0,1,0})*glm::vec4(eye-target,0));
}
*/
// COPY_END P04 K

// COPY_BEGIN P04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(glm::mat4(1),Yellow);
*/
// COPY_END P04 D

/*
바꿀 값: O=5도, Shift+O=반대. target은 공전 중심이면서 바라보는 점입니다.
주의: 물체의 공전과 카메라의 공전은 바꾸는 값이 다릅니다. 물체를 공전시키려면 T06을 사용합니다.
같이 찾기: P03, T06
인자 설명:
  OnKey(key, action, mods)
    1 · key: 입력이 발생한 키 코드. GLFW_KEY_SPACE, GLFW_KEY_LEFT 등과 비교합니다.
    2 · action: GLFW_PRESS=처음 누름, GLFW_REPEAT=누른 상태의 반복 입력, GLFW_RELEASE=놓음. 토글은 PRESS에서만 처리합니다.
    3 · mods: Shift/Ctrl/Alt 등의 수정키 비트 집합. mods & GLFW_MOD_SHIFT가 0이 아니면 Shift가 함께 눌린 상태입니다. 기본 콜백이 세 값을 전달합니다.
  R(degrees, axis)
    1 · degrees: 회전각, 단위는 도. 15=15도, -15=반대 회전. 내부에서 라디안으로 변환하므로 직접 radians를 적용하지 않습니다.
    2 · axis: {x,y,z} 회전축 벡터 하나. {1,0,0}=X, {0,1,0}=Y, {0,0,1}=Z. {0,0,0}은 사용하지 않습니다.
  glm::vec3(x, y, z) / glm::vec3(s) / glm::vec3(v4)
    1 · x / 2 · y / 3 · z: 세 숫자를 전달하면 각 성분으로 저장합니다. 위치/방향에서는 X/Y/Z, 색으로 쓰면 R/G/B입니다.
    1 · s (숫자 하나): 세 성분을 모두 같은 값으로 만듭니다. glm::vec3(0)은 {0,0,0}입니다.
    1 · v4 (vec4 하나): vec4의 x,y,z 성분만 가져오고 w는 제외합니다. 이 변환 자체가 w로 나누지는 않습니다.
  glm::vec4(v3, w) / glm::vec4(x, y, z, w)
    1 · v3: xyz에 넣을 3D 위치 또는 방향 벡터.
    2 · w (v3, w 형태): 1=위치라 이동 행렬의 영향을 받음, 0=방향이라 이동의 영향을 받지 않음. 카메라 시선 회전에는 0을 씁니다.
    1 · x / 2 · y / 3 · z / 4 · w: 숫자 네 개를 전달하면 각 성분을 직접 설정합니다. I06의 화면 좌표에서는 z=-1이 가까운 면, z=1이 먼 면이며 w=1로 시작합니다.
  Ground()
    없음: base에 정해진 바닥을 그립니다. 크기·위치를 인자로 받지 않으므로 바닥을 직접 조절하려면 D06의 Box를 사용합니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  glm::mat4(diagonal)
    1 · diagonal: 대각 성분 값. 1이면 대각만 1이고 나머지는 0인 단위행렬이 되어 모델 변형을 하지 않습니다. 모든 성분을 1로 채우는 의미가 아닙니다.
*/

/*
기능 P05 | 화면 분할 | 3D
검색어: 뷰포트 다중 시점 정면도 평면도
하는 일: 같은 장면을 왼쪽 원근도와 오른쪽 평면도로 그립니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN P05 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
void DrawViewportScene() {
    Box(T({-1,0,0}),Yellow);
    Box(T({1,0,0})*S({0.5f,2,0.5f}),Blue);
}
*/
// COPY_END P05 G

// COPY_BEGIN P05 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D = false;
*/
// COPY_END P05 R

// COPY_BEGIN P05 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
int w=framebufferWidth,h=framebufferHeight,left=w/2;
SetView(0,0,left,h,{6,5,9},{0,0,0},{0,1,0},true);
DrawViewportScene();
SetView(left,0,w-left,h,{0,12,0},{0,0,0},{0,0,-1},false);
DrawViewportScene();
*/
// COPY_END P05 D

/*
바꿀 값: SetView의 앞 네 값은 x,y,너비,높이(픽셀)입니다. DrawViewportScene의 내용만 원하는 장면으로 바꿉니다.
주의: OnUpdate는 프레임당 한 번만 호출합니다. 화면마다 glClear를 호출하지 않습니다. 위에서 볼 때 up은 시선과 평행하지 않게 {0,0,-1}을 씁니다.
같이 찾기: P01
인자 설명:
  SetView(x, y, width, height, from, at, up, usePerspective)
    1 · x: 뷰포트 왼쪽 아래 모서리의 X 좌표, 프레임버퍼 픽셀 단위.
    2 · y: 뷰포트 왼쪽 아래 모서리의 Y 좌표, 프레임버퍼 픽셀 단위. +Y가 위이며 2D 마우스 논리 좌표와 방향이 다릅니다.
    3 · width: 뷰포트 너비, 픽셀 단위. 0보다 커야 합니다.
    4 · height: 뷰포트 높이, 픽셀 단위. 0보다 커야 하며 width/height로 종횡비를 계산합니다.
    5 · from: 카메라 위치 {x,y,z}. 전체 화면 기본 설정에서는 eye입니다.
    6 · at: 바라보는 점 {x,y,z}. 방향 벡터가 아닌 위치이며 from과 같으면 안 됩니다. 기본 설정에서는 target입니다.
    7 · up: 화면 위쪽을 정할 방향 벡터. 보통 {0,1,0}, 바로 위에서 내려다볼 때는 {0,0,-1}. 0벡터 또는 시선과 평행한 벡터는 피합니다.
    8 · usePerspective: true=원근 투영, false=직교 투영. 현재 base의 원근 시야각은 45도이며 이 인자는 시야각 숫자가 아닙니다.
  DrawViewportScene()
    없음: 같은 장면을 다시 그립니다. 호출 전에 SetView로 정한 시점이 적용되며, 다른 장면을 만들려면 함수 본문의 Box들을 바꿉니다.
  Box(model, color)
    1 · model: 위치·회전·크기를 합친 행렬 하나. T(...) * R(...) * S(...) 전체가 첫 번째 인자입니다. 기본 상자는 원점 중심, 각 변 길이 1입니다.
    2 · color: {r,g,b} 또는 Yellow/Red 등의 색. 각 값 0~1. 면별 명암은 Box 함수에서 자동으로 다르게 적용합니다.
  T(p)
    1 · p: {x,y,z} 이동 벡터 하나. 세 숫자는 X/Y/Z축 이동량입니다. 단독 모델에 적용하면 중심 위치가 되고, 부모 행렬 뒤에서는 부모 좌표계에 대한 이동입니다.
  S(size)
    1 · size: {x,y,z} 축별 크기 배율 하나. Box의 기본 한 변이 1이므로 {6,0.2,0.8}은 전체 길이·두께·폭이 됩니다. Sphere에서는 축별 반지름입니다. 0이면 해당 축이 납작해집니다.
*/

/*
기능 L01 | 선택 조명 켜기·끄기·위치·색 | 3D
검색어: 선택 조명 켜기·끄기·위치·색
하는 일: 기존 Box/Sphere/Primitive에 환경광·난반사·정반사를 적용합니다. 셰이더는 이미 이 파일에 포함되어 있습니다.
붙일 곳: R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN L01 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
lightPosition={3,5,4}; lightColor={1,1,1};
ambientStrength=0.2f; diffuseStrength=0.8f; specularStrength=0.35f; shininess=32;
lightAttenuation=0.02f;
*/
// COPY_END L01 R

// COPY_BEGIN L01 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(key==GLFW_KEY_L && action==GLFW_PRESS) lightOn=!lightOn;
*/
// COPY_END L01 K

// COPY_BEGIN L01 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Box(T({-1,0.5f,0}),Yellow);
Sphere(T({1,0.7f,0})*S({0.7f,0.7f,0.7f}),Blue);
DrawLightMarker();
*/
// COPY_END L01 D

/*
바꿀 값: lightPosition={x,y,z}는 월드 좌표. lightColor={r,g,b}는 각 0~1. L은 광원만 꺼서 약한 환경광을 남깁니다. lightingEnabled=false면 조명 기능 전체를 끄고 고정색으로 그립니다.
주의: 기본 상태는 lightingEnabled=false입니다. 조명 문제에서만 R 코드를 복사하세요. 2D, 점, 선은 고정색으로 표시합니다. 그림자는 생성하지 않습니다.
인자 설명:
  DrawLightMarker(radius=0.12f)
    radius: 광원 위치를 나타내는 구의 반지름입니다. 조명 범위나 밝기에는 영향을 주지 않습니다.
*/

/*
기능 L02 | 광원 공전·반지름·높이·시작·정지 | 3D
검색어: 광원 공전·반지름·높이·시작·정지
하는 일: 공전 행렬로 실제 광원 위치를 갱신합니다. P 시작, S 정지입니다.
붙일 곳: G=전역: FEATURE_BLOCK_END 위 / R=OnReset 내부 / K=OnKey 내부 / U=OnUpdate 내부 / D=OnDraw 내부
*/

// COPY_BEGIN L02 G — 전역: FEATURE_BLOCK_END 위; 아래 주석 안의 코드만 복사
/*
float lampAngle=0, lampSpeed=45, lampRadius=4, lampHeight=3;
bool lampMoving=false;
glm::vec3 lampCenter(0);
*/
// COPY_END L02 G

// COPY_BEGIN L02 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
lampAngle=0; lampMoving=false;
lightPosition=lampCenter+glm::vec3(lampRadius,lampHeight,0);
*/
// COPY_END L02 R

// COPY_BEGIN L02 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS) {
    if(key==GLFW_KEY_P) lampMoving=true;
    if(key==GLFW_KEY_S) lampMoving=false;
}
*/
// COPY_END L02 K

// COPY_BEGIN L02 U — OnUpdate 내부; 아래 주석 안의 코드만 복사
/*
if(lampMoving) lampAngle+=lampSpeed*dt;
lightPosition=glm::vec3(T(lampCenter)*R(lampAngle,{0,1,0})
                       *glm::vec4(lampRadius,lampHeight,0,1));
*/
// COPY_END L02 U

// COPY_BEGIN L02 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(T({-1,0.5f,0}),Yellow);
Sphere(T({1,0.7f,0})*S({0.7f,0.7f,0.7f}),Blue);
DrawLightMarker();
*/
// COPY_END L02 D

/*
바꿀 값: lampRadius=공전 반지름, lampHeight=중심 기준 높이, lampCenter=공전 중심, lampSpeed=초당 회전각(음수는 반대 방향).
주의: 광원 표시만 돌리지 말고 lightPosition을 바꿉니다. 방과 함께 이동할 광원은 동일한 room 행렬을 위치 계산 맨 앞에 곱합니다. direction은 w=0, 위치는 w=1입니다.
인자 설명: 위의 바꿀 값과 공통 변환 공식을 참고합니다.
*/

/*
기능 L03 | 점광원·방향광 선택 | 3D
검색어: 점광원·방향광 선택
하는 일: 1은 위치와 거리 감쇠가 있는 점광원, 2는 모든 위치에 같은 방향으로 비추는 방향광입니다.
붙일 곳: R=OnReset 내부 / K=OnKey 내부 / D=OnDraw 내부
*/

// COPY_BEGIN L03 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false; lightingEnabled=true; lightOn=true;
pointLight=true; lightPosition={3,5,4}; lightDirection={-1,-1,-1};
*/
// COPY_END L03 R

// COPY_BEGIN L03 K — OnKey 내부; 아래 주석 안의 코드만 복사
/*
if(action==GLFW_PRESS) {
    if(key==GLFW_KEY_1) pointLight=true;
    if(key==GLFW_KEY_2) pointLight=false;
}
*/
// COPY_END L03 K

// COPY_BEGIN L03 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
Ground();
Box(T({0,0.5f,0})*R(25,{0,1,0}),Yellow);
if(pointLight) DrawLightMarker();
*/
// COPY_END L03 D

/*
바꿀 값: lightDirection은 빛의 진행 방향입니다. {0,-1,0}은 위에서 아래로 비춥니다. 물체에서 광원으로 향하는 L은 셰이더에서 -lightDirection으로 계산합니다.
주의: 방향광에서는 lightPosition과 lightAttenuation이 적용되지 않습니다. lightDirection={0,0,0}을 사용하지 않습니다.
인자 설명: 위의 바꿀 값과 공통 변환 공식을 참고합니다.
*/

/*
기능 L04 | 재질·환경광·난반사·정반사·반짝임 | 3D
검색어: 재질·환경광·난반사·정반사·반짝임
하는 일: 같은 모양에서도 재질 값으로 표면의 밝기와 반짝임을 바꿉니다.
붙일 곳: R=OnReset 내부 / D=OnDraw 내부
*/

// COPY_BEGIN L04 R — OnReset 내부; 아래 주석 안의 코드만 복사
/*
use2D=false; lightingEnabled=true; lightOn=true; pointLight=true;
lightPosition={3,5,4}; lightColor={1,1,1};
ambientStrength=0.2f; diffuseStrength=0.8f; specularStrength=0.7f;
shininess=64; lightAttenuation=0.02f;
*/
// COPY_END L04 R

// COPY_BEGIN L04 D — OnDraw 내부; 아래 주석 안의 코드만 복사
/*
float savedSpecular=specularStrength, savedShininess=shininess;
specularStrength=0; // 왼쪽: 반짝임 없는 표면
Sphere(T({-1,1,0}),Blue);
specularStrength=0.8f; shininess=64; // 오른쪽: 좁고 밝은 반짝임
Sphere(T({1,1,0}),Blue);
specularStrength=savedSpecular; shininess=savedShininess; // 다음 물체를 위해 복원
DrawLightMarker();
*/
// COPY_END L04 D

/*
바꿀 값: ambientStrength=어두운 면의 기본 밝기, diffuseStrength=빛을 향하는 면의 밝기, specularStrength=반짝임 세기(0이면 없음), shininess=반짝임 지수(클수록 좁음, 1 이상). lightAttenuation=거리 제곱 감쇠(0 이상).
주의: 값은 그리기 호출 직전에 설정합니다. 한 물체만 바꾼 뒤 원래 값을 복원하세요. 비균일 확대에는 transpose(inverse(mat3(model)))로 법선을 보정합니다. 크기 0인 순간은 조명을 생략합니다.
인자 설명: 위의 바꿀 값과 공통 변환 공식을 참고합니다.
*/

/*
조합 안내 — 같은 물체의 상태를 공유하기

# 기능 번호로 조합하기

코드와 사용법은 이 파일의 '기능 번호'로 검색합니다.

## 시소와 손잡이를 자동으로 함께 기울이기: T04 + A02

1. A02의 전역, OnReset, OnUpdate 코드를 넣습니다. waveAngle이 매 프레임 바뀝니다.
2. 그리기는 T04의 OnDraw 코드만 사용합니다.
3. T04의 angle 초기값을 15.0f에서 waveAngle로 바꿉니다.
4. 기존에 만든 손잡이들의 행렬 맨 앞에도 tilt *를 붙입니다. 받침대에는 붙이지 않습니다.

판과 손잡이는 모두 같은 tilt를 사용합니다. 가로봉의 기존 X축 90도 회전은 봉을 눕히는 동작이므로 유지합니다.
A02의 판 그리기까지 추가하면 판이 두 개 생깁니다.

## 드래그한 같은 도형을 목표점에 붙이기: I04 + C03

1. I04 전체를 붙여 드래그를 먼저 완성합니다.
2. C03의 별도 snapCenter와 그리기는 복사하지 않습니다. 실제 드래그 상태인 dragCenter를 사용합니다.
3. I04의 OnMouse 안에서 버튼을 놓을 때 dragging=false로 만드는 한 줄을 아래 코드로 교체합니다.

[복사할 코드]
if (button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_RELEASE) {
    if (dragging && glm::length(dragCenter-glm::vec2(600,300))<=45)
        dragCenter={600,300};
    dragging=false;
}
[코드 끝]

목표점은 (600,300), 허용 거리는 45입니다. 판정 전에 dragging을 false로 바꾸면 방금 끌던 도형인지 알 수 없으므로 순서를 유지합니다.
목표 표시가 필요하면 OnDraw에 Rect({600,300},{100,100},Blue,false);를 추가합니다.

## 고른 객체만 축 회전하기: T08

1. T08의 전역, OnReset, OnKey, OnUpdate 코드를 각각 넣습니다. 예제는 y/Shift+y로 시작·방향 변경, s로 정지합니다.
2. turnAxis를 {1,0,0}, {0,1,0}, {0,0,1} 중 하나로 설정해 X/Y/Z축을 고릅니다. turnPivot은 회전축이 지나는 위치입니다.
3. T08의 OnDraw 코드에서 turn을 만드는 첫 줄을 기존 객체들보다 앞에 넣습니다.
4. 회전할 객체의 기존 모델 행렬 앞에 turn *를 붙입니다. 고정할 객체에는 붙이지 않습니다. 예제의 판·부품까지 추가로 그릴 필요는 없습니다.

### 그네의 진자 운동과 전체 Y축 회전 함께 쓰기: T08 + T04 + A02

- T08의 turnAxis={0,1,0}, turnPivot={0,0,0}으로 설정합니다.
- 줄 위쪽 중심으로 만든 기존 tilt는 유지합니다. 그네는 X축, 전체 회전은 Y축입니다.
- 기둥에는 turn * 기존모델, 줄·좌석·사람에는 turn * tilt * 기존모델을 사용합니다.
- 바닥과 아래 상자는 기존 모델로 그립니다. 위의 두 행렬을 붙이지 않습니다.
- 순서는 오른쪽부터 적용됩니다. turn * tilt는 그네를 기울인 뒤 전체를 Y축 회전합니다.
- 기존 tilt를 turn * T(pivot) * R(angle,{1,0,0}) * T(-pivot)로 바꾼 경우에는 줄·좌석·사람 앞에 tilt만 붙입니다. turn을 두 번 곱하지 않습니다.
- 진자 운동은 별도 실행 상태로 제어합니다. S키 처리에서 turnSpeed=0과 진자 실행 상태=false를 함께 설정하면 둘 다 멈춥니다.

## 클릭한 3D 바닥에 육면체 만들기: I06

1. I06의 전역 칸을 통째로 복사합니다. 위치 목록 floorBoxes, 크기·높이 설정과 MouseToFloor 함수가 함께 필요합니다.
2. OnReset에서는 use2D=false와 floorBoxes.clear()를 사용합니다.
3. OnMouse에서는 MouseToFloor(hit)가 true일 때 계산된 3D 중심을 저장합니다. I03의 mouseX/mouseY 저장 코드와 5개 제한은 이 기능에 포함되지 않습니다.
4. OnDraw에서는 바닥을 한 번 그리고, 목록의 각 위치 p에 Box(T(p)*S(...),Yellow)를 호출합니다. glm::mat4(1)만 전달하면 모든 박스가 원점에 겹칩니다.
5. 기존 구의 공전 등은 그대로 조합할 수 있습니다. I06에는 OnUpdate 코드가 필요하지 않습니다.

이미 바닥이 있다면 I06의 바닥 그리기 한 줄은 추가하지 않고, 기존 바닥의 윗면 높이와 범위에 floorY/floorHalfSize를 맞춥니다.
D11 체커 바닥과 조합할 때는 CheckerFloor(count,spacing,floorY)의 floorY를 공유하고 floorHalfSize=count*spacing/2로 설정합니다.
이 파일의 Ground() 윗면은 -0.05이므로 그 바닥을 사용할 때는 floorY=-0.05f로 맞춥니다.
박스 중심 높이는 floorY+boxSize/2입니다. 박스 크기를 변경할 때는 코드의 boxSize를 바꾼 뒤 다시 실행합니다.

## 방 문제에서 찾을 기능

| 필요한 동작 | 기능 번호 |
|---|---|
| 방의 벽·바닥·천장, 내부가 보이게 만들기 | D12 |
| WASD 이동, 물체가 방 밖으로 나가지 않게 제한 | C08 |
| 공이 방의 여섯 경계에서 튕기기 | C09 |
| 장애물 옆면에 막히면 돌아서 걷기 | C10 |
| 방을 기울이면 낮은 쪽으로 미끄러지기 | M08 |
| 바닥을 열어서 물체 떨어뜨리기 | A08 |
| 방과 내부 물체 함께 회전 | T08 + D12 |
| 점프·장애물 위 착지 | C04 + C05 |
| 위쪽 고정 문 열기·축소 | A06 + A03 + I01 |
| 방을 보는 카메라 이동·공전 | P01 ~ P04 |

공통 좌표부터 정합니다. 기본 방은 low={-3,0,-4}, high={3,6,4}여서 가로 6·높이 6·깊이 8, 바닥은 y=0입니다.
상자는 중심 높이=바닥+반높이, 구는 중심 높이=바닥+반지름입니다. C04/C05의 발밑 높이와 중심 높이를 섞지 않습니다.
실습 21 원본의 바닥은 -3입니다. 그 좌표를 복사할 때는 방과 내부 물체의 높이 기준을 함께 맞춥니다.
실습 23 크기로 만들려면 low={-6,0,-6}, high={6,8,6}을 사용하고 C10의 X/Z 반범위도 6/6으로 맞춥니다.

## 방 안에서 공 튕기기: D12 + C09

1. D12의 DrawRoom 함수와 C09의 전역·OnReset·OnUpdate 코드를 붙입니다.
2. OnDraw는 아래 코드로 구성합니다. 방과 공이 같은 room 행렬과 bounceLow/bounceHigh를 공유합니다.
3. room의 각도를 바꿔도 공의 위치·속도·충돌은 방의 로컬 좌표로 계산합니다.

[복사할 코드]
glm::mat4 room=R(20,{0,1,0})*R(10,{0,0,1});
DrawRoom(room,bounceLow,bounceHigh);
Sphere(room*T(ballPosition)*S(glm::vec3(ballRadius)),Yellow);
[코드 끝]

앞면은 보이지 않지만 C09에서는 앞쪽 벽에도 반사합니다. 출입구를 만들면 그 부분의 충돌 조건도 따로 바꿉니다.
실습 21처럼 기울기에 따라 바닥 상자가 미끄러지게 하려면 M08의 slideX/slideSpeed를 사용하고 바닥과 상자에 같은 Z축 기울기를 적용합니다.

## 방 안에서 장애물 피하며 걷기: D12 + C10

1. D12의 DrawRoom 함수와 C10의 전역·OnReset·OnUpdate 코드를 붙입니다.
2. OnDraw는 아래처럼 방, 장애물, 이동 물체를 같은 좌표로 그립니다.

[복사할 코드]
glm::mat4 room(1);
DrawRoom(room,{-3,0,-4},{3,6,4});
for(auto obstacle:roomObstacles)
    Box(room*T(obstacle.center)*S(obstacle.size),Blue);
Box(room*T(walkerCenter)*S(walkerSize),Yellow);
[코드 끝]

로봇으로 바꿀 때는 마지막 Box를 로봇의 몸통·팔다리 그리기로 바꿉니다. 이동 기준이 발밑이면 walkerCenter.y에서 walkerSize.y/2를 뺀 위치를 로봇 전체의 T에 사용합니다.
점프를 붙일 때는 C04/C05를 별도의 상자로 더 그리지 않습니다. 같은 로봇의 발밑 높이와 수직 속도를 갱신하고, 장애물마다 C05의 LandOnTop으로 착지를 확인합니다. 여러 지지면 중 가장 높은 곳을 선택합니다.
C10의 walkerVelocity.y는 0으로 두고 중력은 별도로 한 번만 적용합니다. 방·장애물에 막힐 때 수평 이동만 반전하고 수직 속도는 유지합니다.

## 여는 바닥·앞문을 방에 붙이기

- 바닥: D12의 마지막 인자를 false로 지정해 고정 바닥을 생략합니다. 예: DrawRoom(room,{-3,0,-4},{3,6,4},false,true,false).
- A08의 바닥은 room * HatchModel(hatchAngle), 낙하 상자는 room * T({0,fallCenterY,0}) * S({0.6f,0.6f,0.6f})로 그립니다. A08 기본 바닥은 y=0, 가로 6·깊이 8입니다.
- 낙하가 시작되면 C08/C09의 아래쪽 경계 보정을 끕니다. 바닥 아래로 완전히 나간 물체는 방 옆벽 제한도 더 이상 적용하지 않는 방식으로 확장할 수 있습니다.
- 앞문: D12의 front=false를 유지하고 A06의 DoorModel을 따로 그립니다. 모델 앞에 room * T({0,0,4})를 붙이면 앞쪽 z=4에 배치됩니다.
- 문으로 앞면 전체를 덮으려면 A06의 닫힌 높이와 경첩 높이를 6, 너비를 6으로 맞춥니다. A03의 진행률을 0~1로 바꾸어 DoorModel에 전달하고 I01 패턴으로 열림 목표를 토글합니다.
- 면을 숨기거나 문을 열어도 물리 경계는 자동으로 바뀌지 않습니다. 통과 여부는 충돌 조건에서도 함께 처리합니다.

## 조건이 맞을 때만 이동·보간 시작: C02 + A03

C02의 OverlapRect 판정은 true/false를 반환합니다. OnKey 또는 OnUpdate에서 이 조건을 검사해 시작 위치를 저장하고 진행률을 0으로 설정합니다.
OnUpdate에서는 실행 상태가 true일 때만 A03의 진행률을 갱신합니다. 시작 위치와 진행률을 매 프레임 다시 초기화하지 않습니다.

## 조합 확인

- 같은 물체의 위치·각도·진행률을 어느 변수가 소유하는지 정합니다.
- 같은 물체는 필요한 횟수만 그립니다. 예제마다 있는 그리기를 모두 더하지 않습니다.
- 키가 겹치면 변경하거나 수정키로 구분합니다.
- Reset은 서로의 상태나 좌표계를 덮어쓰지 않게 합칩니다.
- Update는 프레임당 한 번입니다. 다중 화면에서는 같은 상태를 여러 번 그리기만 합니다.
*/

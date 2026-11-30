![Computer Graphics banner](assets/repository-banner.svg)

# Computer Graphics

C++와 OpenGL로 좌표 변환, 계층 모델링, 애니메이션, 카메라를 구현하며 학습한 실습 모음입니다.
작은 도형 조작에서 시작해 행성의 공전과 탱크의 부품·카메라 변환으로 확장합니다.

`C++` · `OpenGL 3.3` · `GLSL` · `GLFW` · `GLEW` · `GLM` · `Visual Studio`

[Highlights](#highlights) · [Repository Map](#repository-map) · [Getting Started](#getting-started) · [Study Notes](#study-notes)

## Highlights

| 실습 | 구현 내용 | 소스 · 해설 |
| --- | --- | --- |
| **16 · Pyramid Animation** | 사각뿔 면의 동시·순차 펼치기, 꼭짓점 기준 회전, 육면체 전환 | [C++](1-4/1-4/1-16.cpp) · [해설](CodeStudy/1-16-pyramid-animation-walkthrough.md) |
| **17 · Model Transforms** | 객체별 이동·회전·크기 조절, 자전과 공전, 두 객체의 자리 교체 | [C++](1-4/1-4/1-17.cpp) · [해설](CodeStudy/1-17-model-transforms-walkthrough.md) |
| **18 · Planet & Moon Orbits** | 중심 구, 행성 3개와 달 3개, 궤도 변환, 투영·와이어프레임 전환 | [C++](1-4/1-4/1-18.cpp) · [해설](CodeStudy/1-18-planet-moon-orbits-walkthrough.md) |
| **19 · Tank & Camera** | 육면체 9개의 계층 모델, 부품 애니메이션, 카메라 이동·자전·공전 | [C++](1-4/1-4/1-19.cpp) · [해설](CodeStudy/1-19-tank-camera-walkthrough.md) |

각 실습은 입력으로 상태를 바꾸고, 시간에 따라 상태를 갱신한 뒤 변환 행렬을 만들어 그립니다.
예를 들어 18번에서는 행성과 궤도를 같은 변환으로 계산하고, 19번에서는 부모 부품의 변환을 자식 부품에 전달합니다.

### From Geometry to Motion

| 단계 | 살펴볼 내용 | 시작점 |
| --- | --- | --- |
| 도형 구성 | 육면체·사각뿔의 면과 정점 | [1-13.cpp](1-4/1-4/1-13.cpp) |
| 모델 변환 | 도형의 이동·회전·크기 변경 | [1-14.cpp](1-4/1-4/1-14.cpp) |
| 애니메이션 | 면별 변환과 시간에 따른 움직임 | [1-15.cpp](1-4/1-4/1-15.cpp) |
| 셰이더 | 정점 변환과 구 표면의 간단한 명암 | [18번 vertex](1-4/1-4/1-18-vertex.glsl) · [fragment](1-4/1-4/1-18-fragment.glsl) |

## Repository Map

| 경로 | 역할 |
| --- | --- |
| [`1-1/`](1-1/) | 키 입력과 배경색 변경 |
| [`1-2/`](1-2/) | 화면 분할과 사각형 상태 관리 |
| [`1-3/`](1-3/) | 사각형 생성·선택·드래그 실습 |
| [`1-4/1-4/`](1-4/1-4/) | 도형 조작, 3D 변환, 애니메이션, GLSL 셰이더 |
| [`CodeStudy/`](CodeStudy/) | 10~19번 실습의 한국어 코드 해설 |
| [`default-Gl/`](default-Gl/) | GLFW/GLEW 초기화와 기본 OpenGL 창 |
| [`warning up/`](warning%20up/) | 초기 C++ 준비 실습을 보관한 원래 폴더 |

각 폴더의 Visual Studio 솔루션은 별도 실습 단위입니다. 저장소 전체가 하나의 실행 파일로 빌드되는 구성은 아닙니다.

## Getting Started

### Environment

- Windows와 Visual Studio의 **Desktop development with C++** 워크로드
- 프로젝트에 지정된 **MSVC v145** 도구 집합과 Windows SDK
- OpenGL 3.3 Core Profile을 지원하는 그래픽 환경
- **GLFW**, **GLEW**, **GLM** 헤더와 x64용 링크 라이브러리

현재 추적 파일에는 GLFW/GLEW/GLM 헤더, `.lib`, `.dll`이 포함되어 있지 않습니다.
사용할 라이브러리를 별도로 준비하고 Visual Studio의 포함·라이브러리 디렉터리를 설정해야 합니다.

| 항목 | 현재 소스·설정에서 사용하는 이름 |
| --- | --- |
| 포함 경로 | `GL/glew.h`, `GL/glfw3.h`, `GL/glm/glm.hpp` |
| x64 링크 입력 | `opengl32.lib`, `glew32.lib`, `glfw3.lib` |
| 셰이더 | 선택한 실습의 `1-N-vertex.glsl`, `1-N-fragment.glsl` |

헤더를 놓는 폴더 구조가 위 `#include` 경로와 맞아야 합니다. 동적 라이브러리를 사용한다면 해당 DLL도 실행 환경에서 찾을 수 있어야 합니다.

### Select an Exercise in Visual Studio

1. [`1-4/1-4.slnx`](1-4/1-4.slnx)를 엽니다.
2. **Debug / x64**를 선택합니다. 현재 기본 실행 소스는 `1-31.cpp`입니다. 실행할 실습의 `.cpp` 하나만 빌드 대상으로 활성화합니다.
3. 다른 실습은 파일 속성의 **Excluded From Build**를 조정해 원하는 `.cpp` 하나만 활성화합니다.
4. 19번까지는 디버깅 작업 디렉터리를 `1-4/1-4`로 설정해 해당 GLSL 파일을 찾도록 합니다. 20~24번과 26~31번은 셰이더가 소스 안에 있습니다. 30·31번의 JPEG/PNG는 빌드할 때 실행 파일 옆 `textures/30-31/`에 자동 복사됩니다.
5. 빌드 후 실행하고, 자세한 키 조작은 해당 [CodeStudy 문서](#study-notes)를 참고합니다.

여러 실습의 `main()`을 동시에 링크하지 않도록 구성별 선택을 확인합니다. 현재 Release 설정에는 여러 실습 소스가 활성화되어 있습니다.

### PowerShell Helper

[`run-exercise.ps1`](1-4/1-4/run-exercise.ps1)의 인터페이스는 다음과 같습니다.

```powershell
cd .\1-4\1-4
.\run-exercise.ps1 -Number 18
.\run-exercise.ps1 -Number 19 -Configuration Debug -BuildOnly
```

| 매개변수 | 허용 값 · 기본값 |
| --- | --- |
| `-Number` | `16`~`24`, `26`~`31` · 기본 `18` |
| `-Configuration` | `Debug`, `Release` · 기본 `Debug` |
| `-BuildOnly` | 실행 없이 빌드만 요청하는 스위치 |

`-Number`로 지정한 소스 하나만 빌드하고 `x64/<Configuration>/1-<Number>/`에 실행 파일을 생성합니다.
Visual Studio의 기존 수동 선택 설정은 그대로 유지됩니다.

### Exercises 20–23

| 소스 | 내용 | 주요 조작 |
| --- | --- | --- |
| [1-20.cpp](1-4/1-4/1-20.cpp) | 번호 상자 5개, ㄱ자 컨베이어 | B 시작/정지, +/- 줌, p/P 원근/직각, 좌우 화살표 공전, R 초기화 |
| [1-21.cpp](1-4/1-4/1-21.cpp) | 공 반사, 기울어진 공간, 육면체 미끄러짐·낙하 | B 공 추가(최대 5개), 왼쪽 드래그 기울이기, z/Z 이동, y/Y 회전, O 바닥 열기, R 초기화 |
| [1-22.cpp](1-4/1-4/1-22.cpp) | 탱크의 원근도·평면도·정면도 | 방향키로 세 화면의 탱크 이동, x/X 카메라 기준 왼쪽/오른쪽, z/Z 전진/후진, y/Y 자전, r/R 공전, C 초기화. 카메라 조작은 왼쪽 원근도에 적용 |
| [1-23.cpp](1-4/1-4/1-23.cpp) | 로봇 보행, 장애물 3개, 점프, 무대 | WASD 방향, +/- 속도, J 제자리 점프 후 착지 시 자동 보행, 공중 WASD로 장애물 오르기, O 문, I 초기화, x/X 카메라 기준 왼쪽/오른쪽 이동, z/Z 전진/후진, y/Y 공전 |

대문자는 Shift와 함께 누릅니다. Q/Esc로 종료합니다. 21번 바닥 열기는 PDF에 키가 없어 O로 지정했습니다.
23번 앞문은 윗모서리를 경첩 축으로 고정하고, 90도까지 위로 젖혀지면서 높이가 8에서 0으로 줄어듭니다. 닫을 때는 반대로 회전하며 원래 높이로 돌아옵니다. 시작 및 초기화 시에는 문이 열려 있어 로봇과 내부가 바로 보입니다. O로 열기·닫기를 전환합니다. 앞문만 양면으로 그려 정면에서도 열림·닫힘이 보이게 하고, 나머지 벽에는 컬링을 적용합니다.
20~23번은 **각 `.cpp` 하나로 실행되는 독립형 소스**입니다. 공통 사용자 헤더나 다른 실습 소스, 외부 GLSL 파일을 참조하지 않습니다.
셰이더 문자열, 정점 생성, 입력, 애니메이션, OpenGL 초기화와 종료가 각 파일에 들어 있습니다.
GLFW/GLEW/GLM 헤더와 링크 라이브러리는 기존 프로젝트 설정대로 필요합니다.

공부할 때는 각 파일의 `main()`에서 시작하여 `ResetObjects()`, `KeyCallback()`, `UpdateAnimation()`, `DrawScene()` 순서로 읽으면 됩니다.
22번은 `DrawScene()` 뒤에 `DrawViewport()`를 읽습니다. 주석에는 행렬 적용 순서, 충돌 경계, 관절 회전, 셰이더 uniform의 역할을 설명했습니다.
한 실행 파일에는 `main()`이 하나만 있어야 하므로 Visual Studio에서 선택한 실습 하나만 빌드하거나 아래 실행 스크립트를 사용합니다.

```powershell
.\run-exercise.ps1 -Number 20
.\run-exercise.ps1 -Number 23 -Configuration Release -BuildOnly
.\tests\20-23-check.ps1 -Number 23
```
검사 스크립트는 실제 숨김 OpenGL 창에서 상태 변화·경계·충돌·점프 착지와 렌더링을 검사합니다.
검사 화면은 `x64/tests/1-<Number>/`에 PPM으로 저장합니다.

### Exercises 26–28: Lighting

각 `.cpp`는 외부 셰이더나 공통 사용자 헤더 없이 단독으로 빌드합니다. 표면 법선, 환경광·난반사·정반사, 거리 감쇠를 사용하고 작은 육면체로 광원 위치를 표시합니다. 새 파일은 Visual Studio에 등록하되 기본 빌드에서 제외했으므로, 실행 스크립트로 번호를 선택하거나 원하는 소스 하나만 빌드 대상으로 설정합니다.

| 소스 | 내용 | 주요 조작 |
| --- | --- | --- |
| [1-26.cpp](1-4/1-4/1-26.cpp) | 녹색 육면체·사각뿔, 광원과 원형 궤도 | N 도형 전환, M 조명 켜기/끄기, Y 객체 자전/정지, r/R 조명 양/음 공전, z/Z 조명 가까이/멀리 |
| [1-27.cpp](1-4/1-4/1-27.cpp) | 중앙의 초록 구와 다른 위치의 파랑·빨강 구 | C 조명 색 변경, r/R 조명을 양/음 방향으로 10도 회전(누르고 있으면 반복) |
| [1-28.cpp](1-4/1-4/1-28.cpp) | 19번 탱크의 조명, 바닥 이동, 카메라 이동·공전 | M 조명 켜기/끄기, C 조명 색 변경, y/Y 조명 양/음 공전, WASD 카메라 -z/-x/+z/+x 이동, r/R 카메라 양/음 공전, 방향키 탱크 이동 |

대문자는 Shift와 함께 누릅니다. 공통으로 I는 초기화, Q/Esc는 종료입니다. 26번의 r/R과 28번의 y/Y·r/R은 같은 방향 키를 다시 누르면 정지하고 반대 방향 키를 누르면 역회전합니다. 26번의 z/Z는 광원과 원형 궤도의 반지름을 함께 바꿉니다.

27·28번의 조명은 흰색으로 시작하고 C를 누르면 빨강·초록·파랑 계열의 세 색을 순환합니다. 26·28번에서 조명을 끄면 직접광이 사라지고 약한 환경광만 남습니다. 28번은 19번의 부품 애니메이션도 유지합니다: B 아래 몸체 높이, T 중앙 몸체 회전, G 포신 회전, P 깃대 회전, L 상부 자리 교환. 기존 D는 이번 실습의 카메라 오른쪽 이동에 사용하므로 높이 조작을 B로 옮겼습니다.

```powershell
cd .\1-4\1-4
.\run-exercise.ps1 -Number 26 -Configuration Release
.\run-exercise.ps1 -Number 27 -Configuration Release
.\run-exercise.ps1 -Number 28 -Configuration Release
.\tests\26-28-check.ps1 -Number 28
```

검사 스크립트의 `-Number`는 26·27·28을 지원합니다. 숨김 OpenGL 창에서 법선·면 방향, 조명에 따른 픽셀 변화, 키 입력, 회전 방향·정지, 초기화, 창 크기 변경을 검사합니다. 추가로 26번의 궤도 반지름, 27번의 구 배치, 28번의 탱크 경계·접지와 카메라 이동을 검증합니다. 화면은 `1-4/1-4/x64/tests/1-<Number>/`에 PPM으로 저장합니다.

검증 결과: 세 실습의 x64 Debug·Release 빌드 성공, 자동 검사 132개 통과(26번 39개, 27번 36개, 28번 57개), 기본 화면과 조명·도형 변경 화면 확인. Debug는 현재 연결된 라이브러리와 런타임 선택이 달라 `LNK4098` 경고가 발생하며 Release 빌드는 경고 없이 성공했습니다. 실제 사용자의 수동 키 조작 확인은 별도입니다.

### Exercise 29: Snow and Lighting

[1-29.cpp](1-4/1-4/1-29.cpp)는 바닥 중앙의 청록색 사각뿔과 수성·금성·지구를 그립니다. 세 행성은 서로 다른 크기·반지름·경사·속도로 계속 공전하며, 처음 광원은 화면 오른쪽 위에 있습니다. 셰이더와 도형 생성 코드를 포함하므로 이 소스 하나만 빌드합니다.

기본 카메라는 위에서 32도 내려다보며 바닥과 행성 궤도 전체를 보여줍니다. 마우스로 장면 중심을 기준으로 회전하거나 거리를 조절할 수 있습니다. 회전 고도와 거리를 제한해 시점이 뒤집히거나 바닥 아래로 내려가지 않으며, 세로 창에서도 수평 시야를 유지합니다.

| 키 | 동작 |
| --- | --- |
| S | 눈 500개 낙하 시작·정지·재개. 정지 중에는 현재 위치를 유지 |
| R | 광원의 y축 공전 시작·정지 |
| N / F | 광원이 중앙으로 가까이 / 멀리 이동. 높이를 유지하며 공전 반지름 변경 |
| + / - | 조명 세기 증가 / 감소. 범위 0~3, 기본 1. 숫자 키패드도 지원 |
| 마우스 왼쪽 드래그 | 장면 중심을 기준으로 시점 회전 |
| 마우스 휠 | 확대 / 축소 |
| C | 카메라만 초기화. 눈·행성·광원 상태 유지 |
| I | 장면·눈·광원·카메라 초기화 |
| Q / Esc | 종료 |

눈은 작은 육면체로 그리며 각자 임의의 속도로 낙하합니다. 밑면이 바닥에 닿으면 위에서 다시 내려옵니다. 조명 세기가 0이면 직접광은 사라지고 약한 환경광은 남습니다.

```powershell
cd .\1-4\1-4
.\run-exercise.ps1 -Number 29 -Configuration Release
.\tests\29-check.ps1
.\tests\29-check.ps1 -Configuration Debug
```

x64 Debug·Release 빌드와 각 구성의 숨김 OpenGL 검사 102개를 통과했습니다. 검사는 눈 낙하·재생성·정지·재개, 행성 궤도, 광원 위치·거리·세기, 픽셀 변화, 프레임 속도 독립성, 초기화·창 크기 변경·종료를 확인합니다. 카메라 검사는 기본 시야 내 바닥·행성 궤도·광원 배치, 드래그와 해제, 포커스 상실, 휠 확대, 회전·거리 제한, 입력 빈도 독립성, 카메라만 초기화, 세로·가로 창을 포함합니다. 캡처는 `1-4/1-4/x64/tests/1-29/<Configuration>/`에 저장됩니다. Debug에는 기존 라이브러리 런타임 충돌 경고 `LNK4098`이 발생합니다.

### Exercises 30–31: Texture Mapping

[1-30.cpp](1-4/1-4/1-30.cpp)는 육면체 6면과 사각뿔 5면에 사용자가 첨부한 사진을 면마다 매핑합니다. [1-31.cpp](1-4/1-4/1-31.cpp)는 여기에 고라니 배경 사진과 반투명 합성을 추가합니다. 두 CPP는 각각 독립적으로 빌드하며 공통 사용자 헤더나 외부 GLSL 파일을 참조하지 않습니다.

첨부 사진 6장을 도형 면에 사용합니다. 왼쪽 면에는 이전 배경 사진인 `1000013161.jpg`를 배치합니다. 마지막 산타 사진은 육면체 밑면에 배치합니다. UV 영역을 조정해 사진 비율을 유지하면서 얼굴 위치를 맞춥니다. PNG의 투명 영역은 밝은 면 색으로 표시하고, 31번 배경은 내려받은 눈밭의 고라니 사진을 내장 이미지 편집 도구로 확장한 이미지입니다. 고라니를 양옆에 3마리씩 총 6마리 배치하고 중앙을 비워 기본 4:3 화면에서 육면체가 고라니를 가리지 않게 했습니다. 파일별 원본 대응, 배경 라이선스, PNG 메타데이터 보정 기록은 [textures/30-31](1-4/1-4/textures/30-31/README.md)에 있습니다. Windows 기본 WIC 디코더로 JPEG/PNG를 RGBA 형식으로 읽으므로 별도 이미지 라이브러리 설치는 필요하지 않습니다.

| 키 | 동작 |
| --- | --- |
| C / P | 육면체 / 사각뿔 선택 |
| x / Shift+X | x축 양 / 음 방향 회전 |
| y / Shift+Y | y축 양 / 음 방향 회전 |
| S | 도형·회전 초기화. 31번은 반투명도 초기화 |
| B | 31번 반투명 켜기 / 끄기 |
| [ / ] | 31번 알파 감소 / 증가. 0.30~1.00, 기본 0.45 |
| Q / Esc | 종료 |

같은 방향 회전 키를 다시 누르면 해당 축만 멈추고, 반대 방향 키를 누르면 역회전합니다. x축·y축을 동시에 회전할 수 있습니다. 31번의 배경은 도형 뒤에 직각투영 사각형으로 그립니다. 반투명 도형은 뒷면부터 앞면 순서로 합성하며, 배경과 반투명 면이 깊이 버퍼를 가리지 않도록 제어합니다.

```powershell
cd .\1-4\1-4
.\run-exercise.ps1 -Number 30 -Configuration Release
.\run-exercise.ps1 -Number 31 -Configuration Release
.\tests\30-31-check.ps1 -Number 30
.\tests\30-31-check.ps1 -Number 31 -Configuration Debug
```

다른 폴더로 실행 파일을 옮길 때는 `textures/30-31/` 폴더도 함께 복사합니다. 소스 폴더에 있는 이미지도 검색하므로 Visual Studio에서 직접 빌드할 수 있습니다. 현재 기본 Debug/x64 실행은 31번입니다.

자동 검사는 30번 55개, 31번 79개로 JPEG/PNG 로딩, 면별 다른 이미지, UV 범위, 밉맵, 도형 전환, 회전 방향·정지, 초기화, 창 크기 변경을 확인합니다. 31번은 배경 유지, 알파 범위, 렌더링 상태 복원, 앞·뒷면 알파 합성 공식을 추가 검증합니다. 캡처는 `1-4/1-4/x64/tests/1-<Number>/<Configuration>/`에 저장합니다.

## Study Notes

코드의 상태 변수, 입력 처리, 변환 순서, 그리기 흐름을 한국어로 정리했습니다.

| 구간 | 해설 |
| --- | --- |
| 2D 도형 조작 | [10 · Shape Matching](CodeStudy/1-10-shape-matching-walkthrough.md) · [11 · Movement & Collision](CodeStudy/1-11-board-movement-collision-walkthrough.md) · [12 · Shape Movement](CodeStudy/1-12-shape-movement-matching-walkthrough.md) |
| 3D 구성과 변환 | [13 · Faces](CodeStudy/1-13-cube-pyramid-faces-walkthrough.md) · [14 · Transforms](CodeStudy/1-14-cube-pyramid-transforms-walkthrough.md) · [15 · Animation](CodeStudy/1-15-cube-pyramid-animation-walkthrough.md) |
| 객체와 장면 | [16 · Pyramid](CodeStudy/1-16-pyramid-animation-walkthrough.md) · [17 · Models](CodeStudy/1-17-model-transforms-walkthrough.md) · [18 · Orbits](CodeStudy/1-18-planet-moon-orbits-walkthrough.md) · [19 · Camera](CodeStudy/1-19-tank-camera-walkthrough.md) |

[`tests/`](1-4/1-4/tests/)에는 일부 실습의 검사 프로그램과 실행 스크립트가 있습니다. 검사 역시 로컬 C++·OpenGL 환경이 필요합니다.

## Related Repositories

- [Data Structure](https://github.com/sanu1227/Data-Structure) — 자료구조와 알고리즘 구현 실습
- [WinAPI](https://github.com/sanu1227/WinAPI) — Windows 이벤트 처리와 데스크톱 프로그램 실습

학습 과정의 코드와 설명을 함께 보관하는 저장소입니다. 라이브러리 설치 상태와 실습별 프로젝트 설정에 따라 추가 환경 구성이 필요할 수 있습니다.

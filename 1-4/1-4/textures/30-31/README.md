# 실습 30·31 텍스처

도형에는 사용자가 이 대화에 첨부한 사진 6장을 사용합니다. 사용자 사진에 임의의 공개 라이선스를 부여하지 않았습니다. 31번 배경에는 이전에 내려받은 고라니 사진을 내장 `image_gen`으로 구도 편집한 이미지를 사용합니다. 고라니를 양옆에 3마리씩 총 6마리 배치하고 가운데 눈밭을 넓혀, 기본 4:3 화면에서 육면체에 가려지지 않도록 했습니다.

| 파일 | 첨부 원본 | 사용 위치 |
| --- | --- | --- |
| photo-01.jpg | 1000013245.jpg | 앞면 |
| photo-02.png | 1000012361.png | 오른쪽 면 |
| photo-03.png | 1000012360.png | 뒷면 |
| photo-04.jpg | 1000013161.jpg | 왼쪽 면: 이전 배경 사진 |
| photo-05.jpg | 1000010131.jpg | 육면체 윗면, 사각뿔 밑면 |
| photo-06.jpg | 1000010117.jpg | 육면체 밑면: 산타 사진 |
| background-original.jpg | [Gorani (Korean water deer) (Hydropotes inermis).jpg](https://commons.wikimedia.org/wiki/File:Gorani_(Korean_water_deer)_(Hydropotes_inermis).jpg) | 편집 전 원본 보관 |
| background.png | background-original.jpg를 내장 image_gen으로 편집 | 31번 배경: 양옆에 배치한 고라니 6마리 |

JPEG 파일은 원본 그대로 복사했습니다. PNG 2장은 원본 eXIf 메타데이터 청크의 체크섬이 잘못되어 디코더가 거부하므로 복사본의 해당 CRC만 바로잡았습니다. 압축된 이미지 데이터, 픽셀, 알파 채널은 변경하지 않았습니다. 첨부 원본은 그대로 남겨두었습니다.

표시할 때 정사각 UV 영역을 선택해 사진 비율을 유지하고, 얼굴이 보이도록 세로 중심을 맞춥니다. PNG 투명 영역에는 밝은 면 색을 합성합니다. 31번 배경은 창 비율에 맞춰 중앙 영역으로 화면을 채웁니다.

빌드 시 이 파일들을 실행 파일 옆 `textures/30-31/`에 복사합니다. 실행 파일을 이동할 때 이미지 폴더도 함께 복사하세요.

## 배경 사진 출처

저작자: 까칠한 감자씨. 원본: [Gorani (Korean water deer) (Hydropotes inermis).jpg](https://commons.wikimedia.org/wiki/File:Gorani_(Korean_water_deer)_(Hydropotes_inermis).jpg). 라이선스: [CC BY-SA 2.5](https://creativecommons.org/licenses/by-sa/2.5). 원본 JPEG는 `background-original.jpg`에 보관했습니다. `background.png`는 고라니 6마리를 양옆에 배치하고 눈밭과 숲을 확장한 AI 편집본입니다. 편집본과 화면 비율에 맞춘 표시용 크롭에도 CC BY-SA 2.5를 적용합니다.

### 배경 편집 지시

원본의 겨울 사진 분위기를 유지한 4:3 배경에 고라니를 총 6마리 배치한다. 왼쪽과 오른쪽에 각각 3마리를 두고, 먼 곳·중간·가까운 곳에서 서 있거나 걷거나 눈 냄새를 맡는 서로 다른 자세로 자연스럽게 배치한다. 육면체가 놓일 가운데 영역은 빈 눈밭으로 유지한다. 고라니끼리 겹치거나 머리·발이 잘리지 않도록 한다. 인물·문자·도형은 넣지 않는다.

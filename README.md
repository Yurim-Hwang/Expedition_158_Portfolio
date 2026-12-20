# Expedition 158 Portfolio

DirectX 11 기반의 《Clair Obscur: Expedition 33》 모작 팀 프로젝트에서 제가 담당한 기능의 구현 코드와 관련 데이터 구조를 정리한 저장소입니다.

전투 카메라 및 시네마틱 시스템과 관련 에디터를 주로 담당했으며, NPC 대화, 스킬트리, 맵 퍼즐 구현에도 참여했습니다.

▶ [프로젝트 시연 영상](https://www.youtube.com/watch?v=G6013RfT6-o)

## 1. 전투 카메라 시스템 및 에디터

### 카메라 시스템

- 기본 카메라 구도와 시간에 따른 연출을 프리셋과 클립으로 분리하여 데이터 기반 구조 설계
- 전투 상황 및 스킬 Phase에 따른 프리셋과 클립 선택 및 적용
- 카메라 모드 관리 및 전환 처리
- 애니메이션 Notify와 EventBus를 활용한 카메라 연출 및 Shake 적용
- 카메라 전환 시 Drift를 점진적으로 적용하고 전환 완료 후에도 경과 시간을 유지하여 움직임이 끊기는 문제 해결

**주요 구현:** [CameraDirector.cpp](Client/Private/CameraDirector.cpp), [BattleTurnCamera.cpp](Client/Private/BattleTurnCamera.cpp), [AN_BattleShot.cpp](Client/Private/AN_BattleShot.cpp), [AN_CameraShake.cpp](Client/Private/AN_CameraShake.cpp)

**데이터 구조:** [CameraPresetTypes.h](Client/Public/CameraPresetTypes.h), [BattleCameraClipTypes.h](Client/Public/BattleCameraClipTypes.h), [BattleCameraProfileTypes.h](Client/Public/BattleCameraProfileTypes.h)

### 카메라 에디터

- ImGui 기반 전투 카메라 연출 편집
- 카메라 모드 전환 및 프레임 단위 프리뷰

**관련 코드:** [BattleCameraPreview_View.cpp](MainEditor/Private/BattleCameraPreview_View.cpp)

## 2. 시네마틱 시스템 및 에디터

### 시네마틱 시스템

- Camera, Actor, Event Track 기반 시네마틱 시퀀스 재생
- 재생 프레임에 따른 이벤트 실행 시점 관리
- 이벤트 타입에 따른 오브젝트 생성 및 제거, 애니메이션 및 사운드 재생, Time Scale 제어

**주요 구현:** [CinematicSequenceRunner.cpp](Client/Private/CinematicSequenceRunner.cpp)

**데이터 구조:** [Cinematic_Types.h](Client/Public/Cinematic_Types.h)

### 시네마틱 에디터

- ImGui와 ImSequencer를 활용한 시네마틱 타임라인 편집
- 키프레임 삽입, 이동 및 상세 데이터 편집

**관련 코드:** [Cinematic_Tool.cpp](MainEditor/Private/Cinematic_Tool.cpp)

## 3. 추가 게임플레이 구현

| 구현 기능 | 주요 구현 내용 | 관련 코드 |
| --- | --- | --- |
| NPC 대화 시스템 | JSON 기반 대사 및 선택지 관리, 대사별 카메라 프리셋 설정 | [DialogueDB.cpp](Client/Private/DialogueDB.cpp), [DialogueTypes.h](Client/Public/DialogueTypes.h), [DialogueCamera.cpp](Client/Private/DialogueCamera.cpp) |
| 스킬트리 | 선행 스킬 및 보유 포인트에 따른 해금 조건 검사, 해금 상태 관리 | [SkillTreeCom.cpp](Client/Private/SkillTreeCom.cpp) |
| 맵 퍼즐 | 이벤트 기반 퍼즐 진행 및 완료 조건 관리 | [PuzzleController.cpp](Client/Private/PuzzleController.cpp), [EyeTarget.cpp](Client/Private/EyeTarget.cpp) |

## 저장소 안내

- `Client/Private/`: 카메라, 시네마틱 및 게임플레이 구현
- `Client/Public/`: 클래스 선언 및 데이터 구조 정의
- `MainEditor/Private/`: 전투 카메라 및 시네마틱 에디터 구현
- `MainEditor/Public/`: 에디터 클래스 선언

원본 프로젝트의 디렉터리 구조를 유지하여 담당 기능의 구현 파일과 코드 이해에 필요한 헤더 파일을 정리했습니다. 일부 데이터 정의는 팀에서 공동으로 사용하고 수정한 코드입니다.

전체 엔진, 외부 라이브러리, 에셋 및 빌드 결과물을 제외한 코드 열람용 저장소이며, 독립적인 빌드 및 실행은 지원하지 않습니다.

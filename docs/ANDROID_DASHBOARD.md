# Android 하단 화면 대시보드 · 1P 자동 조리 — 인수인계 문서

Retroid Pocket Duo(두 번째 화면)용 하단 대시보드와 캠프 요리 자동화를 이어서 작업할 사람(Codex 포함)을 위한 문서다.
빌드·실행 기본은 `android/README.md`, AI 동료 요리 자체는 `docs/AI_COOKING.md`를 본다. 이 문서는 그 위에 얹은 것만 다룬다.

마지막 갱신: 2026-12-07. 기준 빌드: CUSA10209-1.00(한국어판). 모든 게임 코드 주소는 이 빌드의 이미지 오프셋이다
(이미지 베이스 0x800000000, `boot.bin`(DCPBOOT1) 파일 오프셋 = 0xbbf410 + 가상 주소).

## 0. 꼭 지킬 것

- 안내·UI 문구는 한국어.
- 기기 설치는 `adb install -r --no-incremental build-android/dcp-android.apk`만 쓴다. 설치 직후 강제 종료(`am force-stop`)
  금지 — 세이브가 날아간 적이 있다. 설치·재시작은 사용자가 시킬 때만 한다.
- 예전 앱 세이브 `/sdcard/Android/data/dev.dcpport.android/files/user/savedata`는 건드리기 전에 백업.
- 게임 파일(PS4 PKG에서 뽑은 데이터, 거기서 만든 PNG 포함)은 기기와 저장소 밖 폴더에만 둔다. 저장소에 넣지 않는다.
- `~/Code/MHXXRecomp`는 다른 작업이 쓰는 폴더라 건드리지 않는다.
- 기기 adb 시리얼 `7f552a57`. 연결이 자주 끊긴다.
- 게임 메모리 위치는 추측·실험보다 정적 분석(역어셈블)으로 찾는다. 사용자가 그렇게 원한다.

## 1. 현황

| 항목 | 상태 |
| --- | --- |
| 하단 대시보드 창(던전·요리·정보 탭), 홈 갔다 와도 복구, 하단 터치가 게임 입력을 뺏지 않음 | 완료, 기기 확인 |
| 백그라운드에서 돌아오면 Vulkan 표면 재생성 | 완료, 기기 확인 |
| 설명서 탭: 두 손가락 확대(1.0~4.0)·드래그·화면 맞춤 | 코드·빌드·좌표 테스트 완료, **변경 후 기기 미확인** |
| 요리 탭: 탁자에서 집을 수 있는 캠프 재료만 표시, 캠프 밖에서는 대기 안내 | 완료 |
| 요리 탭: 접시에 담긴 요리 그림 70장(35 재료 × 팬/냄비) | 완료, 그림 파일은 기기에 아직 안 올림 |
| 1P 자동 조리(그림 누르면 조리 → 빈 접시에 놓기, 취소 버튼) | 완료, Mac 모의 테스트 통과, **기기 미확인** |
| 커서 터치 배치(스틱 대신 커서를 목표에 바로 놓기) — 동료·1P 공통 | 완료, Mac 모의 테스트 통과, **기기 미확인** |
| 동료 템포 단축, 안드로이드에서 동작별 로그 끄기 | 완료 |
| 던전 탭: 상자·문 목록(종류·방향·상자 열림 여부) | 코드 완료, **기기 미확인** |
| 던전: 자동 상자 열기·문 열기 | 코드 완료, 기본 켜짐, **기기 동작 미확인** |
| 던전: 가능한 룬워드 목록·터치한 조합 자동 입력 | 코드·모의 테스트 완료, **기기 동작 미확인** |
| 원래 메뉴에서 대시보드 기능과 겹치는 항목 비활성 | 해당 기능 생길 때마다. 지금까지 겹치는 것 없음 |
| 요리 장면 버벅임(52~55fps, 가끔 33ms 프레임), Turnip, 음성 지연 | 원인 미확인 |

## 2. 구조

```
android/java/dev/dcpsrc/android/DcpActivity.java      SDL 액티비티. 2초마다 대시보드 재표시, onStop에서 닫음
android/java/dev/dcpsrc/android/DashPresentation.java  두 번째 화면 Presentation. 포커스·터치 안 뺏는 창 플래그
                                                       loadUi(): dash_cache/ui/<슬롯>_<이름>.png → 텍스처 슬롯 1..7
                                                       loadTab(): dash_cache/t<탭>/ 의 페이지 그림 → 슬롯 0
android/dash_gles.c        대시보드 GLES 표면·렌더 스레드, 텍스처 슬롯 8개(dcp_dash_texture)
gpu/shim/dcp_dash.cpp      ImGui 화면: CookingTab / DungeonTab / 정보 탭, DishPicture, OrderStatus
src/ai_cooking*.c          캠프 요리: 스냅샷, AI 동료 실행기, 1P 주문, 훅
src/dungeon_objects.c      던전 상자·문 스냅샷
android/dbg_mem.c          개발용 메모리 조회(아래 7절)
tools/dish_atlas.py        요리 그림 아틀라스 생성(게임 파일 → 저장소 밖)
tools/dash_assets.py       텍스트 시트·설명서·UI 그림 추출(게임 파일 → 저장소 밖)
```

대시보드는 게임 메모리를 직접 읽지 않는다. 게임 스레드가 시퀀스 잠금으로 스냅샷을 내보내고
(`ai_cooking_snapshot`, `dungeon_objects_snapshot`, `ai_cooking_order_status`), 대시보드 스레드는 그것만 읽는다.
대시보드 → 게임 방향은 원자 변수 한 칸(`ai_cooking_order`)뿐이다.

기기의 `files/dash_cache/` 구성:

```
text/ItemList_KR.txt   아이템 이름, 줄 번호 = 아이템 ID
t0..t3/                정보 탭 페이지 그림
ui/1_corner.png 2_divider.png 3_ribbon.png 4_fleur.png   장식(슬롯 1~4)
ui/5_dishes.png        요리 아틀라스(슬롯 5) ← 새로 올려야 함
fonts/
```

## 3. 요리 그림 (FMBS 해독)

캠프 장면 스프라이트 `stage/camp_{a00,b00,c00,common00}.mbs`(+ 같은 이름 `.ftx` 텍스처)에서 뽑는다.

```bash
python3 tools/cpk_extract.py extract DRACRO.CPK ~/Code/dcp-android-assets/raw stage/camp_
python3 tools/dish_atlas.py ~/Code/dcp-android-assets/raw ~/Code/dcp-android-assets/dash_cache
adb -s 7f552a57 push ~/Code/dcp-android-assets/dash_cache/ui/5_dishes.png /sdcard/Android/data/dev.dcpsrc.android/files/dash_cache/ui/
```

아틀라스: 10열 × 7행, 칸 192×160, 칸 번호 = (아이템 − 118) × 2 + (냄비면 1).

FMBS 레이아웃(리틀 엔디언):

| 위치 | 내용 |
| --- | --- |
| 0x50 | 개수: u32 파츠, u16 ?, u16 UV 쿼드, u16 위치 쿼드, u16 1, u16 1, u16 변환, u16 키프레임, u16 세트, u16 애니, u16 트랙, u16 ? |
| 0xa0 | u64 오프셋 배열 h[0..12] |
| h[3] | UV 점(float u, v; 텍스처 크기 곱함). 쿼드당 6점: 중심, 꼭짓점 4개, 닫는 점 |
| h[4] | 위치 점(float x, y), 같은 6점 구조 |
| h[6] | 파츠 16바이트 `<IBBHHHHH>`: id, 0, ?, page<<8, 0, UV쿼드, ?, 위치쿼드. page = `<camp>_arranged0<page>` 텍스처 |
| h[8] | 세트 0x1c: bbox 4f, u32 첫 파츠, u16, u16 파츠 수, u32 |
| h[9] | 변환 0x24: 위치, …, 배율 1.0 1.0, 색 |
| h[10] | 키프레임 0x20: u32 세트, u16 변환, u16 지속 프레임, … |
| h[11] | 애니메이션 0x30: bbox 4f, 이름[0x18], u16 첫 트랙, u16 트랙 수, u32 |
| h[12] | 트랙 0x18: u16 첫 키프레임, u16 키프레임 수, u32 길이(프레임) |

연결: 애니 이름 → 트랙 → 키프레임 → 세트 → 파츠. (트랙 표를 건너뛰고 애니의 `first`를 키프레임·파츠 번호로 읽으면 엉뚱한
조각이 나온다.) 파츠 id 1501은 그림자(감산 합성)라 뺀다.

접시 그림 = `camp_common00`의 `DISHUP_IDLE_DISH1_1`(접시 뒤) + 각 캠프의 `S5_DISHUP_<PAN|POT>_<코드>`(요리) +
`DISHUP_IDLE_DISH1_2`(접시 앞). 셋 다 같은 원점이라 그대로 겹치면 된다.

재료 코드 → 아이템 ID는 `tools/dish_atlas.py`의 `ITEMS`. 요리 아이템 ID = 재료 + 547(팬) / + 587(냄비).

## 4. 1P 자동 조리 (주문)

사용 흐름: 캠프 요리 시간에 하단 요리 탭에서 요리 그림을 누르면 1P 커서가 알아서 그 재료를 집는다. 그림의
조리기구(팬/냄비)에 넣고 가장 좋은 단계까지 젓고 꺼낸 뒤, 빈 접시(1P 접시 먼저)에 놓고 조작을 1P에게 돌려준다.
조리 중에는 1P 조작이 막히고, 상단에 상태와 **취소** 버튼이 나온다.

API(`src/ai_cooking.h`):

```c
void ai_cooking_order(int item, int variant);                          /* 아무 스레드. 재료가 아닌 item은 취소 */
int  ai_cooking_order_status(int *item, int *variant, const char **reason); /* AiCookOrderState */
```

구현(`src/ai_cooking.c`):

- 요청은 `order_request` 원자 변수 하나(0 없음, −1 취소, 1 + item×2 + variant). 게임 스레드 `ai_cooking_frame`이 받는다.
- `order_begin`: 첫 HUMAN 좌석(커서 있음)의 Agent를 초기화하고 프로필을 `ai_cook_order_profile()`로 둔다.
  흐름은 예약 → 재료 선택 → 집기 → 넣기 → 지켜보며 젓기 → 꺼내기 → 받을 접시 → 담기 → 끝. 레시피 가중치는 Host Helper 것을 쓴다.
- `plan_recipe`는 주문 좌석에 대해 그 재료·그 조리기구 종류(`ai_cook_cookware_variant(pot)`)만 후보로 둔다.
- `player_seat()`: 주문 중인 1P는 "사람이 손으로 쓰는 커서" 판정에서 빠진다. 안 빼면 자기 커서가 재료나 접시 위에 있다는
  이유로 스스로 막힌다.
- 주문 좌석은 미식가(Gourmet) 첫 레시피 대기에서도 빠진다(빼기 전에는 최대 2.5초 멈췄다).
- 주문은 AI 동료 설정과 무관하게 돈다. 온라인(원격 플레이어 착석) 캠프에서는 거부한다.
- 끝나는 경우: 담으면 DONE("served"), 취소·다른 요리로 교체는 CANCELLED, 아래는 FAILED.
  - 1P 커서 없음
  - 캠프 끝
  - 재료나 조리기구가 4초 동안 안 비음("no ingredient or cookware")
  - 진행이 20초 동안 막힘("stuck")
  - 요리 시간 + 45초 초과("timeout")
- 끝난 프레임에 바로 구동 마스크에서 빠지고 입력을 0으로 돌린다.
- 하단 이유 문구의 한국어 대응표는 `dcp_dash.cpp`의 `OrderStatus()`에 있다.
- 로그 이벤트: `PLAYER_ORDER_START`, `PLAYER_ORDER_END`(이유·걸린 프레임·마지막 막힘 사유).

## 5. 커서 터치 배치 (느림·버벅임 개선)

첫 버전 동료는 스틱으로 커서를 끌고 갔다. 게임 커서는 스틱을 누르고 있어야 속도가 붙고, 목표 앞에서 미리 놓은 뒤
톡톡 두드려 맞췄다. 그래서 느리고 끊겨 보였다. 지금은 터치처럼 **커서를 목표 점에 바로 놓는다**.

정적 분석 근거(CUSA10209-1.00 주소):

- 캠프의 호버(터치) 판정 0x2b8230~: 매 프레임 각 좌석 커서(`units + 0x1a0 + 좌석×0x20`)의 `+0x3f0/+0x3f4` 점으로
  물건 가상함수 +0x30(맞음 검사)을 부르고, 가장 가까운 것에 +0x38(호버)을 건다. 즉 커서 점만 맞으면 그 물건이 잡힌다.
- 커서 갱신 0x39a332~0x39a3ee: 컨트롤러(`커서 + 0x9b8`)의 자체 점 `+0xabc/+0xac0`에 속도 `+0xac4/+0xac8`을 더하고,
  0x56f5e0(레이어 행렬로 화면 → 캠프 좌표 변환)을 거쳐 커서 `+0x38fc/+0x3900`과 `+0x3f0/+0x3f4`에 쓴다. 이 쓰기는
  스틱이 움직인 프레임(`컨트롤러 + 0xae8` ≠ 0)에만 일어난다.

구현:

- `src/ai_cooking.c` `steer()`: 터치 모드면 스틱 대신 `AiCookInput.touch/touch_x/touch_y`를 낸다(캠프 커서 범위 ±620, ±340로 자름).
  모든 이동이 이 함수 하나를 거친다.
- `src/ai_cooking_hooks.c` `place_cursor()`: 커서 점과 사본을 쓰고 컨트롤러 속도를 0으로 한다. 컨트롤러 점은
  `learn_mapping()`이 게임 자신이 커서를 움직인 프레임들에서 축별 1차식(캠프 = 배율 × 컨트롤러 + 오프셋)을 최소제곱으로
  배운 뒤에 역산해서 쓴다. 이렇게 해야 주문이 끝나고 1P가 스틱을 밀 때 커서가 원래 자리로 튀지 않는다. 배우기 전이면
  컨트롤러 점은 그대로 둔다(그 경우 다음 스틱 입력 때 한 번 튈 수 있음).
- 되돌리기: 기기 `files/env.txt`에 `DCP_AI_COOK_STICK=1` → 첫 버전 스틱 방식.
- 동료 템포(`src/ai_cooking_profiles.c`)도 줄였다. 동작 사이 반응 대기를 대략 절반, 멈칫 확률·시간도 줄였다.
  버튼 누름 길이(hold)는 사람 기준 범위를 지키려고 그대로 뒀다.
- 안드로이드에서는 동작마다 한 줄씩 찍던 로그를 끈다(게임 스레드 쓰기 비용). 다시 보려면 `env.txt`에 `DCP_AI_COOK_LOG=1`.
  캠프 요약은 그대로 나온다.

모의 캠프 결과(`tests/ai_cooking_tests.cpp`, 같은 시드):

| | 스틱(첫 버전) | 터치 배치 |
| --- | --- | --- |
| 접시 담기 평균/최대 | 47~52 / 64 프레임 | 14 / 16 프레임 |
| 동료 3명 캠프 서빙 수 | 15~16 | 18 |
| 동료 1명 캠프 서빙 수 | 5 | 6 |

**기기에서 확인할 것**(모의 테스트로는 못 보는 것):

1. 놓인 커서가 실제로 호버를 잡는지. 손 아이콘이 목표 위로 바로 가는지.
2. 들고 있는 재료·요리가 커서를 따라오는지.
3. 주문이 끝난 뒤 1P가 스틱을 밀 때 커서가 튀지 않는지.

안 되면 먼저 `DCP_AI_COOK_STICK=1`로 예전 방식이 되는지 보고, `DCP_AI_COOK_LOG=1`로 `HOVER_ACTUAL`·`TARGET_SEARCH_STARTED`
이벤트를 본다.

## 6. 던전 탭 (상자·문)

`src/dungeon_objects.c`. `character_highlight_observe_local_unit`(매 프레임 로컬 플레이어 유닛)에서 10번에 한 번 읽는다.
이미지의 0x7945c8에 "DcTreasureBox" 문자열이 있을 때만 켠다(빌드 확인).

- 경로: 유닛 +0x1e0 → 액터, 액터 +0x998 → 월드, 월드 +0xa0/+0xa8 = 0x20바이트 항목 시작/끝, 항목 +8 = 액터.
- 액터: +0 vtable, +0x103 상태, +0x3f0 위치 x/y/z, +0x7b8 서브타입, +0x9b8 → AI(AI +0x1e0 → 액터).
- 클래스(vtable 이미지 오프셋으로 판정):

  | 클래스 | id | vtable |
  | --- | --- | --- |
  | TreasureBox | 0x62 | 0xb86a70 |
  | IronGate | 0x3b | 0xa1f800 |
  | GargoyleGate | 0x33 | 0x9fb550 |
  | Keyhole | 0x60 | 0xa257e0 |
  | Casket | 0x6f | 0x95b9f0 |
  | Flask | 0x71 | 0x95e4a0 |
  | WoodenBox | 0x6e | 0x95a480 |

- 정정: 액터 +0x38e1은 도둑 작업 레코드의 이용 가능 플래그이다. bit0=1을 열림으로 해석하면
  요청 가능한 상자를 제외하게 된다. 아래 “도둑 오토” 절의 실제 요청 경로를 기준으로 한다.
- 아직 모르는 것:
  - 철문 열림 상태: DcAI_IronGate 동기화(0x2225e0/0x222640)가 AI +0xaa0(byte), +0xaa4, +0xaa8, +0xaac를 보낸다. 어느 것인지 미확정.
  - 자동 열기: 플레이어가 상자·문을 여는 동작 함수. 상호작용 질의 0x3dfd60이 내는 동작을 누가 실행하는지 따라가면 된다.
- 스테이지 로더: 0x5d3d2(배치 레코드 크기 0x3d8, 생성자 0x455c70, [+0x354] 클래스, [+0x358] 변형).
  이름 → 클래스 id 0x4491b0, 액터 팩토리 0x2b8cbc(점프 테이블 0x755920), AI 팩토리 0x2bbd7f(점프 테이블 0x755ee8).

### 룬워드

룬석은 액터 팩토리 목록에 없다. 스테이지 이벤트(.bsb의 `rune0`, `RUNE`, `RuneEvent`, `HIDDEN_ITEM` 레코드)로 생긴다.
LW 스테이지 파일의 rune0 레코드는 이름 +0xf3이 항상 3,4,5라서, 실제 룬은 런타임에 정해진다. 다음 단계는 RuneEvent
처리 코드를 정적으로 따라가 현재 스테이지의 룬 목록이 어디 쌓이는지 찾는 것이다. 룬은 스테이지 고정분과 랜덤분이 섞여 있다.

## 7. 개발 도구

- `android/dbg_mem.c`: 기기 `files/dbg/req.txt`(adb로 쓰고 `chmod 666`)를 1초마다 읽는다. 결과는 `dbg/out.txt` 등.
  - 명령: `find <hex>`, `ascii <text>`, `dump <hexaddr> <len>`, `snap <name>`, `diff a b [c= | c!]`.
  - `find` 뒤에 숫자를 붙이지 말 것(바이트로 읽힌다).
  - 게스트 메모리는 상주 페이지만 읽는다(mincore). 안 건드린 sparse memfd 페이지를 읽으면 메모리가 잡혀 lowmemorykiller가
    게임을 죽인 적이 있다.
- 역공학 스크립트(저장소 밖): `~/Code/dcp-android-assets/re/`
  - `img.py`: boot.bin 헤더
  - `disx.py <hex주소> <hex길이>`: capstone 역어셈블. `dis.py`라는 이름은 파이썬 표준 모듈과 충돌한다.
  - `mbs_render.py`: FMBS 실험판
- 테스트(Mac에서 바로):

  ```bash
  D=$(mktemp -d); for f in ai_cooking ai_cooking_profiles ai_cooking_recipes ai_cooking_hooks guest_hook; do clang -c -std=gnu11 -O1 -Isrc src/$f.c -o $D/$f.o; done
  clang++ -std=c++20 -O1 -Isrc -DDCP_SOURCE_DIR=\"$PWD\" tests/ai_cooking_tests.cpp $D/*.o -o $D/cooktests && $D/cooktests | tail -1
  ```

  마지막 줄이 `AI Cooking tests: N checks, 0 failed`여야 한다. `Quiet` 블록 안의 CHECK 실패는 출력이 안 보이니,
  검사는 블록 밖에서 한다.
- 빌드: `android/build-native.sh && android/build-apk.sh` → `build-android/dcp-android.apk`.

## 8. 다음 할 일 (우선순위)

1. 기기 확인: 아틀라스 push, APK 설치(사용자 지시 후), 캠프에서 1P 주문과 동료 터치 배치를 본다(5절 확인 목록).
2. 던전 상자·문 목록 기기 확인. 철문 열림 상태 확정.
3. 상자·문 자동 열기: 열기 동작 함수 찾기. 원래 메뉴에 같은 기능이 있으면 그 항목은 비활성 처리.
4. 룬워드 목록·자동 선택(6절).
5. 요리 장면 버벅임: 로그를 끈 뒤에도 33ms 프레임이 남는지부터 본다. 그다음 Turnip, 음성 지연.

## 9. 2026-12-07 하단 UI·터치·룬 선택 후속 수정

- 문·상자 자동 열기는 기본 켜짐을 유지한다.
- 룬워드는 활성화 가능한 조합 목록만 표시한다. **사용자가 조합 버튼을 터치한 경우에만** 필요한 룬을 자동 입력하고 게임이 발동한다.
  기존의 45틱 후 첫 번째 조합 자동 선택은 삭제했다. 입력 직전에 현재 룬으로 가능한 조합인지 다시 확인한다.
- 던전 보조의 최신 분석·구현 상태는 `android/HANDOFF_dungeon_assist.md`를 우선한다. 위 1·6·8절의 미착수 표시는 이전 기록이다.
- 기존 게임의 리본·구분 문양 비율을 유지하고 장식·탭 선택 표시·버튼 테두리를 조정했다. 정보 탭 이름은 설명서로 바꿨다.
- 설명서는 Android `ScaleGestureDetector` → JNI → 대시보드 렌더 스레드로 핀치를 전달한다.
  손가락 중심을 기준으로 확대하며 한 손가락 드래그로 이동한다. 축소 시 중앙 정렬, 화면 밖 이동 제한, 화면 맞춤을 지원한다.
  두 손가락 조작은 기존 버튼 누름을 취소하고 손가락을 모두 뗄 때까지 일반 터치를 차단한다.
- 페이지 요청은 Java/UI와 렌더 스레드 사이의 원자 변수로 전달한다.
- 검사: Android 네이티브 빌드, Java 컴파일, 뷰포트 좌표 테스트, ASan/UBSan 룬 선택 모의 테스트.
  룬 테스트는 2,000틱 무입력 대기·터치한 조합의 누락 룬만 입력·실행 시 불가능해진 조합 거부·문/상자 기본 자동 유지 확인을 포함한다.
- 핀치 확대·룬 터치 선택 APK는 사용자 지시에 따라 세이브·설정 백업 후 ADB 설치 완료(`Success`). 설치 후 강제 종료·재실행은 하지 않았다. 실제 손가락 핀치와 게임 내 발동 동작은 미확인이다.

```bash
c++ -std=c++17 -Wall -Wextra -Werror tests/dash_viewport_tests.cpp -o /tmp/dash-viewport-tests && /tmp/dash-viewport-tests
clang -std=gnu11 -Wall -Wextra -Werror -fsanitize=address,undefined tests/dungeon_assist_rune_tests.c -lm -o /tmp/dungeon-rune-tests && /tmp/dungeon-rune-tests
```

## 10. TODO: 온라인 실기 확인

- [ ] Android에서 온라인 연결·로그인 상태 확인.
- [ ] 방 생성 및 다른 기기에서 참가 확인.
- [ ] 다른 기기가 만든 방에 Android로 참가 확인.
- [ ] 협동 플레이 중 이동·전투·스테이지 전환이 서로 동기화되는지 확인.
- [ ] 연결 해제 후 재접속·방 재참가 확인.

아직 검증하지 않았으므로 온라인 정상 동작으로 표시하지 않는다. 온라인 던전 보조 훅의 제약은 `android/HANDOFF_dungeon_assist.md`를 참고한다.

## 11. 원본 메뉴 리소스 기반 UI 후속 개선

- 원본 `Menu.mbs`의 `TownMenu` 지도, `INN_1` 나무 간판, `TOWER_GROUND` 창 가장자리, `F_GUILD_CURSOR` 선택 효과를 사용한다.
- 원본 `Menu_arranged036.png`의 상자·음식·펼친 책 삽화를 세로 탐색 메뉴로 사용한다.
- 오른쪽 내용 창은 원본 가장자리를 나눠 그려 모서리 비율을 유지한다. 요리 목록은 재료·팬·냄비 3열로 정리했다.
- 위치는 `DashLayout` 한 곳에서 정한다. 바깥·안쪽 여백은 24px, 왼쪽 메뉴 간격은 16px이며 그림 하단과 이름 기준선을 통일했다.
  설명서 조작은 아래 중앙에 같은 폭의 이전·화면 맞춤·다음 버튼을 놓고, 안내 문구도 중앙 정렬했다.
  던전 상태 설명과 요리 좌석 정보는 별도 줄로 표시해 가로 넘침을 줄였다.
- 스킨은 슬롯 6이다. PNG는 저장소 밖에서만 생성하며 APK에 포함하지 않는다. 이 후속 버전은 아직 기기에 설치하지 않았다.

```bash
python3 tools/dashboard_skin.py ../dcp-android-assets /tmp/dcp-dashboard-skin
# 사용자 설치 지시 후 새 APK와 함께 전달할 파일:
# /tmp/dcp-dashboard-skin/ui/6_menu_skin.png
# → /sdcard/Android/data/dev.dcpsrc.android/files/dash_cache/ui/6_menu_skin.png
```

## 자동 동작 실패 수정 (실기 로그 074 기준)

- 문·상자: 오브젝트의 월드 좌표를 액터 레이어(`+0x274`)에서 커서 레이어로 변환한 뒤 포인터 역변환을 한다.
  이전에는 스크롤 뒤 x=2452 같은 월드 좌표를 화면 포인터 좌표로 사용해 2,000 이상 빗나갔다.
  정지한 컨트롤러는 액터 점을 갱신하지 않으므로 커서 액터 점·사본도 함께 배치한다. 클릭 전 검사는 전 프레임 점으로 한다.
- 요리: 위치만 쓰면 `cursor +0x1bb`가 0이라 `0x2b8274 → 0x39a450`에서 호버 검사 자체가 생략된다.
  구동 중 활성 상태를 유지하고 구동을 놓을 때 기존 값을 복구한다. 목표에 도착해 touch 출력이 없는 프레임에도 유지한다.
- 룬: 소지 여부는 좌석 `+0x92[26]`에서 읽는다. 비석은 game `+0xb8`의 이벤트 트리를 순회해
  DcEventRune(vtable `0xbd4c10`)의 `+0xa19` 룬·`+0x1f8` 출처를 읽는다. 숨김·사용 완료 상태는 제외한다.
  첫 룬을 누르기 전(state 0)에도 조합을 표시하며, 버튼을 눌렀을 때만 입력한다. 먼저 한 룬으로 창을 열고
  state 2 전환을 확인한 뒤 나머지를 다시 검증해 입력한다. 비석과 소지 룬은 출처가 다르므로 TTF 같은 중복 글자도 계산한다.
- 검사: 요리 모의 테스트, ASan/UBSan 룬 선택·미선택 조합·숨김 비석·중복 글자·스크롤/배율 좌표 변환 검사.
  변경 후 실제 플레이는 아직 확인하지 않았다.

## 감시·로그 부하 감소

- 룬 조합용 이벤트 트리 순회·게임 가상함수 호출·스냅샷 갱신을 60Hz에서 10Hz로 줄였다.
  사용자가 조합을 누르거나 첫 룬의 창 열림을 기다릴 때는 주기를 우회해 즉시 재검증한다.
- 상자·문 오브젝트 순회는 로컬 1P 관찰자에서만 실행한다. 다른 플레이어 틱마다 중복 실행하던 경로를 없앴다.
- 오브젝트 개수가 달라질 때 전체 좌표·메모리 꼬리를 출력하던 로그와 룬 창 경로 로그를 제거했다.
- Android 요리는 5초마다 에이전트 상세 상태를 출력하지 않는다. 시작·종료 요약은 유지한다.
  이벤트 로그가 꺼져 있고 이벤트 수신자도 없으면 공통 JSON·문맥 생성도 생략한다.
- 기기의 env.txt는 백업 후 DCP_PERF_DIAG=0으로 변경했다. GPU fence 완료 추적 스레드와 대기 진단은 다음 정상 실행부터 꺼진다.
- 회귀 검사: 600프레임당 룬 정기 갱신 100회, 터치·창 대기 시 즉시 갱신, 룬/좌표 ASan·UBSan 검사,
  요리 59,199개 검사 통과. Android 네이티브 빌드 통과. 실제 FPS 개선은 아직 측정하지 않았다.

## 상자 위치는 맞지만 열리지 않는 후속 수정

- 커서 갱신 `0x39a947`은 액터 `+0x1bb` 활성 상태를 읽는다. 활성 상태가 0인 경우
  `0x39aa5e..0x39aba9`가 포인터 좌표 대신 플레이어 발밑 좌표를 클릭에 사용한다.
  기존 자동 열기는 위치만 배치하므로 상자 위치가 맞아도 이 분기를 탈 수 있었다.
- 자동 열기 동안 커서 활성 상태를 유지하고 완료·실패·룬 창 전환·기능 끄기 때 기존 상태를 복구한다.
  스테이지 전환 시에는 현재 슬롯의 커서를 다시 확인해 오래된 포인터로 쓰지 않는다.
- 추가 매 프레임 탐색이나 로그는 없다. ASan/UBSan으로 활성 유지·성공/실패 시 복구·이미 활성인 커서 유지·
  커서 교체 시 오래된 주소를 건드리지 않는 검사를 통과했다. 기기 미연결로 변경 후 실기 확인은 아직이다.

## 재료가 움찔하지만 조리가 시작되지 않는 입력 수정

- 가상 패드의 버튼 놓기 신호를 잘못된 byte 4에 쓰고 있었다. 네이티브 액션 놓기 판정 `0x445b0`은
  `pad + raw*5 +0x2b`, 즉 버튼 레코드 byte 3을 읽는다. `press_confirm`을 byte 3으로 고쳤다.
- 회귀 검사는 실제 가상 패드가 만들어진 뒤 누름·유지·놓기·다음 유휴 프레임을 보내고,
  네이티브 판정이 읽는 위치에서 각 신호가 한 번만 나타나는지 검사한다.
- 하단 재료 목록은 `ai_cooking_available_ingredients`로 조리기와 같은 탁자 재료 판정을 쓴다.
  들고 있음·조리 중·출현 대기 상태를 제외하며, 같은 재료는 한 번만 표시한다.
- 캠프 상태가 없거나 오래됐을 때 35종 전체 도감으로 돌아가던 동작은 제거했다. 캠프 연결 대기 안내를 표시한다.
- 요리 검사 59,206개 통과. 추가 반복 로그나 감시 스레드는 없다. 기기 미연결 상태이므로 변경 후 실기 동작은 미확인이다.

## 요리 테스트 기록 시작·종료

- 요리 탭 위쪽의 **테스트 기록 시작**을 누르고 요리 하나를 재현한 뒤 **테스트 기록 종료**를 누른다.
  캠프를 인식하지 못하는 상태에서도 버튼은 표시되므로, 캠프 진입 전부터 켤 수 있다.
- 화면 영상이 아니라 입력·게임 상태 이벤트를 현재 `files/logs/dragons_crown_pro_NNN.log`에 기록한다.
  `TEST_RECORD_START` / `TEST_RECORD_STOP`과 같은 session 번호로 묶어서 읽는다.
- `INPUT_EDGE`에는 실제 가상 패드의 held/pressed/released 값이 들어간다. 단계 결과에는 커서·호버·보유 물체와
  젓기/꺼내기/서빙 핸들러가 들어왔는지, 집기/조리/서빙 성공 판정이 들어간다.
- 기본 꺼짐, 설정에 저장하지 않음. 별도 스레드·폴링 추가 없음. 최대 2,000개 이벤트에서 자동 종료한다.
- 켜기·끄기·중복 요청·꺼진 구간 배제·실제 버튼 놓기 필드·기록 상한 회귀 검사 포함, 총 59,217개 검사 통과.
  기기에서 버튼 터치·로그 저장은 아직 확인하지 않았다.

## 문 인식 감사: 철문 손잡이 누락

대상 실행 파일 CUSA10209-1.00을 직접 읽어 생성 경로를 대조했다. 기존 철문·가고일 문·열쇠구멍 vtable 주소는 맞았다.

| 대상 | factory class id | 생성자 | actor vtable |
| --- | --- | --- | --- |
| 철문 본체 | 0x3b | 0x21f5b0 | 0xa1f800 |
| 가고일 문 | 0x33 | 0x1e4ba0 | 0x9fb550 |
| 열쇠구멍 | 0x60 | 0x225e20 | 0xa257e0 |
| 철문 손잡이 (누락되어 있던 별도 액터) | 0x7d | 0x221770 | 0xa21830 |

- IronGateHand는 actor factory `0x2b9def → 0x2b9e03 → 0x221770` 경로로 생성한다.
  `+0xd70`은 액션 ID에 대한 애니메이션 매핑으로 보이며, 도둑 터치 가능 여부의 근거로 사용하지 않는다.
  문 액터의 이름이나 손잡이 유무로 자동 터치를 허용하지 않는다. 아래의 실제 도둑 작업 등록 목록으로 판정한다.
- 생성기가 `actor +0x2980`에 class id를 기록하는 `0x2bb180..0x2bb18a`를 확인했다.
  이 종류 ID로 먼저 인식하고, 생성 직후 ID 미설정(-4) 상태는 기존 vtable 대조로 인식한다.
- 기존 코드는 48개 표시 대상을 모으면 액터 순회를 중단했다. 이제 같은 주기의 한 번 순회에서 뒤쪽 문까지 보고,
  한도를 넘으면 장식물보다 문·손잡이·열쇠구멍을 우선 남긴다. 스캔 주기나 로그를 추가하지 않았다.
- `tests/dungeon_objects_tests.c`: 종류 ID와 vtable 인식, 별도 손잡이, 알 수 없는 종류 배제, 빈 방 전환,
  48개 장식물 뒤 손잡이 보존을 ASan/UBSan으로 확인한다. boot.bin 인자를 주면 원본 게임의 점프 테이블·생성자
  vtable 쓰기·종류 필드 쓰기·도둑 작업 목록과 이벤트 클릭 콜백도 직접 대조한다.
- 기기에서 문을 인식하고 실제로 여는 동작은 아직 확인하지 않았다.

```bash
clang -std=gnu11 -Wall -Wextra -Werror -fsanitize=address,undefined tests/dungeon_objects_tests.c -o /tmp/dungeon-objects-tests
/tmp/dungeon-objects-tests /path/to/CUSA10209-1.00/boot.bin
```

## 도둑 오토: 실제 요청 대상 기준

- 원본 요청 경로 `0x337c0 → 0x3d16f0 → 0x3d18a0`를 확인했다. 이벤트 매니저
  `game+0xb8`의 `+0x448/+0x450` 벡터에 등록된 작업 레코드를 조회한다 (`0x448820`).
  타입 1은 배경 이벤트 `+0x340`, 타입 3은 보물상자 액터 `+0x38c0`이다.
- 나무문 같은 배경 이벤트는 액터 목록에서 찾을 수 없으므로 등록된 타입 1도 스냅샷에 넣는다.
  동일 이벤트 클래스의 룬(`+0xa10` bit 0x10)은 자동 선택에서 제외한다. 종류 이름만으로
  철문·손잡이·열쇠구멍·관을 클릭하던 허용 목록은 제거했다.
- 보물상자 `+0x38e1` bit 0을 “열림”으로 보던 기존 해석은 잘못이었다.
  이 필드는 도둑 작업 레코드 `+0x21`의 이용 가능 플래그이며, 실제 요청은 low bits == 3을 요구한다.
  요청 가능한 상자를 이미 열린 것으로 배제하던 오류를 수정했다. 이용 불가만으로 열림을 단정하지 않는다.
- 선택 직전에 원본 `0x79ed0(record, game)` 판정도 호출해 도둑이 바쁘거나 없으면 기다린다.
  클릭 중에도 작업 등록 여부를 다시 확인한다. 이벤트 조준점은 원본 터치 판정 `0x453bb0`과 같은
  캐시 좌표 `+0xa84/+0xa88`, 레이어 `+0x24c + 1`을 사용한다.
- 열린 상태를 직접 쓰거나 도둑을 이동시키지 않는다. 기존 포인터 활성화·좌표 투영·터치패드 클릭으로
  게임의 정상 터치 요청을 발생시킨다. UI 표기는 “도둑 오토”로 맞췄다.
- ASan/UBSan 검사: 액터 목록에 없는 등록 이벤트, 48개 목록에서의 보존, 룬 배제, 요청 불가 상태,
  등록 해제, 잘못된 벡터 범위, 상자 이용 가능 플래그, 원본이 제외하는 상자 subtype 5, 이벤트 좌표 투영.
  원본 실행 파일 계약 검사도 통과했다. 실기 동작과 APK 설치는 아직 확인하지 않았다.

## 룬 선택 UI: 마을 연구 기록 방식

- 던전 룬 목록을 알파벳 버튼에서 원본 룬 문양 3개와 한국어 효과 설명으로 변경했다.
  현재 사용 가능한 조합만 표시하고, 항목을 터치했을 때만 기존 자동 입력을 요청한다.
  선택된 룬도 원본 문양으로 표시한다. 너비에 따라 최대 3열로 배치한다. 필드 룬은 흰 문양, 소지 룬은 원본 D/E/S/T/R/M 룬석으로 표시한다.
  RMZ처럼 필드 룬이 뒤에 있으면 필드 룬부터 입력한다. 창에 보낸 글자가 추가된 뒤에만 다음 룬을 입력한다.
- 아래 화면 왼쪽 위 게임 메뉴에서 환경 설정 및 치트 메뉴를 조작한다. 온라인 방에 들어가면 치트 항목을 잠근다.
- `tools/rune_atlas.py`는 `Interface.mbs`의 `RUNE_ALPHABET` 26개 스프라이트를 원본 텍스처에서 렌더링한다.
  `SystemMsg_KR` 1564..1586 / 1587..1609에서 이름·효과를 읽고 실제 21개 조합 순서로 재배열한다.
  게임 원본과 생성물은 저장소 밖에 둔다.
- 생성물은 `ui/7_runes.png`(1024×512, 128px 셀 8열)와 `text/RuneWords.tsv`이다.
  `android/build-apk.sh`가 `DCP_RUNE_UI` 또는 무시되는 `build-android/rune-ui`에서 읽어 APK에 넣는다.
  룬 이미지는 APK에서 읽어 구형 캐시보다 우선한다. 연구 기록 텍스트는 렌더러 시작 전에 준비한다.
  외부 파일이 있으면 기존 파일을 사용한다. 프레임마다 파일을 읽거나 추가 로그를 출력하지 않는다.
- 확인: Android 네이티브·Java·APK 빌드, APK 안의 이미지/텍스트 바이트 대조, 32개 셀 유효성,
  21개 조합 ID를 사용자 원본 boot.bin 테이블과 대조, 기존 룬 입력 회귀 검사.
  실제 RuneCard 코드를 호스트 ImGui로 그려 넓은 화면/좁은 화면의 문양·한국어 줄바꿈을 확인했다.
  이 미리보기는 실기 화면이 아니며, APK 설치와 실기 표시·터치는 아직 확인하지 않았다.

```bash
# ITEM_ROOT/stage 에 player/UseItem00.mbs 와 player/UseItem00.ftx 를 복사해 둔다.
python3 tools/rune_atlas.py /path/to/dcp-android-assets /tmp/dcp-rune-ui "$ITEM_ROOT"
python3 tools/dashboard_skin.py /path/to/dcp-android-assets /tmp/dcp-rune-ui
DCP_RUNE_UI=/tmp/dcp-rune-ui android/build-apk.sh
```

## 나무문 미인식·상자 일부만 처리: 실기 보고 후 보완

- USB로 079 로그 파일명까지 확인했으나 연결이 반복해서 끊겨 로그 본문과 문 앞 메모리는 받지 못했다.
  아래 변경은 원본 실행 파일과 호스트 회귀 검사로 확인한 조건 보완이며 실기 성공 판정은 아니다.
- 원본 `0x453610/0x453800`은 `+0xa10` bit 0x10과 룬 문자 ID를 함께 본다.
  bit 0x10 하나만으로 룬으로 분류해 모든 도둑 이벤트에서 제외하던 필터를 수정했다.
  실제 문자 ID 0..25가 있는 룬만 제외하고, 같은 플래그의 문자 범위 밖 도둑 작업은 유지한다.
- `0x3d18a0`의 도둑 요청은 등록 레코드 타입과 이용 가능 비트를 확인한다. 룬에서 본 unit state 1/2를
  도둑 이벤트 전체에 추가 요구하던 조건은 제거했다. 등록 해제·이용 불가·실제 룬 배제는 유지한다.
- 상자 4회/이벤트 2회 뒤 방 전체에서 영구 제외하던 상한을 없앴다. 기본 재시도 간격은 유지하고
  반복 실패하면 최대 1800틱까지 간격을 늘린다. 도둑이 바쁘면 기존 원본 판정으로 기다린다.
  조준 시작만으로 클릭 횟수를 소모하지 않고, 실제 합성 클릭 단계에 도달했을 때만 센다.
- ASan/UBSan: 같은 포인터 플래그의 문자 ID 25/26 경계, 등록된 state 0/3 이벤트 유지,
  실제 룬·등록 해제·이용 불가 배제, 조준 취소의 클릭 횟수 미소모, 다수 실패 후 대기·재시도,
  재시도 지연 상한, 기존 룬 선택 회귀 검사를 통과했다.

## 사용자 지정 재시도: 처리될 때까지 초당 1회

- 위의 지수형 대기는 사용자 요청으로 제거했다. `CLOCK_MONOTONIC` 기준 1000ms 간격으로 같은
  미처리 도둑 대상을 반복 터치한다. 프레임 수나 시도 횟수가 늘어도 간격을 늘리거나 포기하지 않는다.
- 다음 클릭 직전에 조준하며, 실제 합성 클릭 시작도 별도 시간 게이트로 제한한다. 프레임이 늦어지거나
  일시 정지에서 돌아와도 밀린 클릭을 몰아서 보내지 않는다. 새 스레드나 감시 루프는 추가하지 않았다.
- 요청 가능한 현재 대상이 있으면 더 가까운 다른 상자로 옮겨가지 않는다. 등록 해제·요청 불가·완료된
  대상은 클릭을 중단하고 다음 후보로 넘어간다. 원본의 “도둑이 바쁨” 판정을 자동 터치의 추가 차단
  조건으로 쓰지 않으며, 반복 터치를 수락할지는 정상 게임 터치 핸들러가 결정한다.
- ASan/UBSan 검사: 조준 취소, 999ms 재클릭 차단/1000ms 허용, 프레임 수 15/120 변화에도 같은 시간 간격,
  20회 이상 계속 재시도, 정지 후 클릭 몰아보내기 방지, 기존 대상 우선, 완료 후 중단/다른 대상 선택,
  기존 룬 입력과 나무문 인식 조건 회귀 검사 통과. 실기 클릭 간격과 실제 열림은 아직 확인하지 않았다.

## 맥 단독 검사: 요리 입력과 문·상자 요청

```bash
bash tools/test-interactions-native.sh /external/path/to/CUSA10209-1.00/boot.bin
```

- `tools/test-cooking-native.sh`의 실제 C 후크 패드 생성 → 원본 입력 함수 검사 24개와,
  `tools/dungeon_native_probe.py`의 원본 문·상자 관련 검사 23개를 함께 실행한다.
- 문·상자는 원본 actor/event vtable의 클릭 콜백, 게임 컨텍스트 getter, 도둑 actor/AI lookup,
  등록 작업 조회, 커서 활성 판정, 이벤트 이용 가능 판정을 격리 x86 VM에서 실행한다.
  비활성 상자·제외 subtype·도둑 없음·작업 불가 플래그·상태값 0/1/2/3·바쁜 도둑도 검사한다.
- 메모리는 합성 fixture이다. 도둑 AI 요청 함수 `0x3d16f0`의 진입점에서 전달 인자를 기록하고 반환한다.
  이벤트 클릭 알림과 선택적인 UI 모드 알림도 관찰 경계로 둔다. 실제 도둑 이동·열림·요리 완성은 실행하지 않는다.
- 기존 대상 인식과 1초 간격·계속 재시도·완료 중단·룬 선택 호스트 회귀 검사는 ASan/UBSan으로 함께 실행한다.
  JSON과 검사 로그는 기본 `/tmp/dcp-interaction-native-reports`에 둔다.
- 실제 게임 화면의 단독 재생, Android 터치 전달과 Box64 검증은 범위 밖이다. 이 검사 통과를 실기 성공으로
  표시하지 않는다. 게임 데이터와 세이브를 수정하지 않고 기기에 접속하지 않는다.

원본 코드 분리 검사에서 확인한 비활성 상자 조건도 자동 후보 판정에 반영했다. 원본 보물상자 클릭
콜백 `0x3e1e70`은 actor status `+0x103 == 0`이면 도둑에게 요청하지 않는다. 이제 등록 레코드의 준비
비트가 남아 있어도 그런 상자는 후보에서 제외한다. 비활성 상자를 계속 우선해 다른 요청 가능한 대상을
막는 것을 방지한다. 원본 VM의 비활성 상자 검사와 호스트 인식 회귀 검사를 함께 확인했다.

## 2026-12-12: 실제 요리 실패 로그 080의 커서 복귀 수정

- 기기 로그 080..086을 `/tmp/dcp-cooking-failure-20261212`에 수집했다. 083/085는 동료 자동 요리 off,
  자동 주문 기록이 없으므로 입력 속도 실패의 근거로 쓰지 않았다. 080에는 실제 PLAYER_ORDER와 입력 edge가 있다.
- 080의 1P 버튼 놓기 edge 26개가 모두 기존 위치 `(468.5,115.6)`에서 관측됐다. 예를 들어 frame 474에서
  `(-488.5,-33.5)` 재료 위에서 눌렀으나 frame 481 놓기 때 원래 위치로 돌아가고, 482에는 다른 재료를 hover한다.
  press/release latch는 각각 다음 frame에 소비됐으므로 이 로그는 버튼 신호 미전달보다 목표 위치 유지 실패를 보여준다.
- 기존 코드는 이동할 때만 actor 좌표를 쓰고, 멈춤·누름·유지·놓기 동안은 위치를 재적용하지 않았다.
  controller 좌표 동기화도 자연스러운 이동 샘플 8개 이상을 학습한 뒤에만 가능했다.
- CUSA10209-1.00의 검증된 원본 변환 함수 `0x56f5e0`으로 controller layer 41 ↔ cursor layer 40을 맞춘다.
  객체 hit point도 객체 layer에서 cursor layer로 변환한다. 샘플 학습 없이 첫 동작부터 동기화한다.
  다른 빌드는 기존 학습 경로를 유지한다. 원본 함수 주소는 빌드명·이미지 범위·함수 바이트를 검증한다.
- 조준점을 보관해 조준 후 움직임이 없는 프레임에도 같은 actor/copy/controller 좌표를 재적용한다.
  자동 조작이 끝나면 anchor를 해제한다. layer pair당 affine 계수는 manager frame에서 재사용해
  각 좌석의 매 hold마다 원본 함수를 중복 호출하지 않는다. 입력 시간·게임 타이머·세이브는 바꾸지 않는다.
- 호스트 검사 59,327개 통과. 로그의 좌표 튐을 30프레임 주입해도 목표 유지, 이전 controller 위치 덮어쓰기,
  교차 축이 있는 변환의 역산, 다른 layer의 재료 좌표 투영, 추가 변환 호출 억제, 조작 종료 후 해제를 검사했다.
  Android 네이티브 빌드 통과. 실기에서 요리 완료까지 성공한 것은 아직 확인하지 않았다.

### Follow-up: the held-device path still replaced the controller point

The first cursor-position fix did not isolate the later native held-device movement call. Original function
`0x3998d0` reads global physical pointer input and overwrites the controller even when the cursor-pad hook returns
an isolated virtual pad. The new call hook at a uniquely located window skips this path only for the currently
owned camp touch anchor. Native confirm/release and interaction dispatch remain intact. See AI_COOKING.md for
original-code probe scope and original-image hook verification. No new post-install failure log has been collected
yet for this follow-up because ADB currently reports no connected device; real-game resolution is unverified.

## 온라인 탭 (2026-12-13)

안드로이드에는 런처가 없어서, 런처 Online 페이지의 친구 관리를 하단 화면 "온라인" 탭으로 옮겼다.

- 표시: 온라인 이름·접속 상태, 내 친구 코드, 지금 들어가 있는 방의 코드(방 코드), 받은 요청, 친구 목록(접속·방·버전 다름), 보낸 요청.
- 동작: 친구 코드로 요청 보내기(8자 키패드), 받은 요청 수락·거절, 보낸 요청 취소, 방 코드로 참가(6자 키패드).
- 방 코드로 참가: 코드를 넣고 게임 네트워크 메뉴에서 무작위 방 참가를 고르면 그 방만 찾는다(`m2_search_room`의 `code`, 예전 `DCP_JOIN_CODE`와 같은 길). 그 방에 들어가면 코드는 자동으로 지워진다.
- 키패드 글자는 서버 코드 글자(`A–Z`에서 I·O 뺀 것, `2–9`)만 있다.
- 구현: `runtime_matching2.cpp`의 게임 로비 연결이 `friends.list`/`friends.requests`/`friends.add`/`friends.accept`/`friends.decline`을 보낸다(런처 `OnlineClient`와 같은 요청). 접속 직후, `friend.*` 이벤트, 탭을 열 때, 탭이 열린 동안 30초마다 다시 읽는다. C 쪽 창구는 `runtime_online_overlay.h`의 `runtime_online_dash_*`.

## 하단 화면 그림을 자기 게임 파일로 만들기 (공유용 빌드)

저장소에는 게임 원본 그림과 글이 없다. 레포를 받은 사람은 자기 게임의 `DRACRO.CPK`, `DRACRO_CK.CPK`(app0 폴더)로
하단 화면에 필요한 것을 모두 만든 뒤 APK에 넣는다. 그러면 APK 하나만 설치해도 하단 화면이 완성된다.

```bash
python3 tools/android_dash_build.py /path/to/app0 ~/dcp-dash-work      # 저장소 밖 폴더
DCP_RUNE_UI=~/dcp-dash-work/apk android/build-apk.sh
```

- `apk/ui/6_menu_skin.png`, `apk/ui/7_runes.png`, `apk/text/RuneWords.tsv`: APK 안에서 바로 읽는다(기기 캐시보다 우선).
- `apk/cache/`: 요리 그림(`ui/5_dishes.png`), 구분선·리본(`ui/2_divider.png`, `ui/3_ribbon.png`, Interface 2쪽에서
  잘라냄), 설명서 10쪽(`t3/`), 아이템 이름(`text/ItemList_KR.txt`), 한글 글꼴(`fonts/game_kr.otf` =
  `other/FOTK-YDParansaeM.OTF`). APK의 `assets/dashboard/cache/`에 들어가고, 앱이 새로 설치될 때마다 한 번
  `files/dash_cache/`에 풀어 놓는다(`DashPresentation.unpackCache`, 표시 파일 `.apk_cache`).
- 단계마다 결과가 있으면 건너뛴다. 처음부터 다시 하려면 작업 폴더를 지운다.

## FEX 판(원본 v2.0.0 앱)에 하단 화면 붙이기 (2026-12-13)

원본 v2.0.0 안드로이드 앱(FEXCore, `io.github.dragonscrownpropc`)에 듀오 하단 화면과 던전 보조, 한글 런처를 얹었다.
Box64 앱(`dev.dcpsrc.android`)은 그대로 둔다.

- **맥에서 빌드**: `tools/build-android.sh [Debug|Release]`. 원본의 `tools/build-android.ps1 -Fex -Gpu`와 같은 단계를
  이 맥에 있는 것으로 한다. NDK r30과 FEX는 `build/android`, 헤더와 OpenSSL은 `../dcp-android-deps/prefix`,
  Gradle 8.9는 처음 한 번 받아 `build/android/gradle-8.9`에 둔다. 결과는 `build/android/apk/dcp-android-<config>.apk`.
- **드라이버**: 듀오(Adreno 722)는 원본이 넣는 Turnip 26.3.1로는 화면이 세로줄로 깨진다. Box64 앱과 같은
  `Turnip_Duo_v5.1`(Mesa 26.99.99)을 원본 패키지 형식(zip + `turnip-driver.txt`)으로 묶어 넣는다
  (`DCP_TURNIP_ASSETS`, 기본 `~/Code/dcp-android-upstream/duo-turnip/assets`).
- **`DCP_DASH`**: 프런트엔드와 상관없는 듀오 기능(하단 화면 메뉴 요청, 던전 보조, 한글 메뉴 글꼴)의 컴파일 조건.
  Box64 빌드(`DCP_DUO`)도 함께 켠다. 적응형 SMAA, ADPF, 5초 성능 줄은 Box64 판 전용(`DCP_DUO`)으로 남는다.
- **게임 함수 호출**: 던전 보조가 게임 함수를 부를 때 `GUEST_CALL`을 쓴다. FEX에서는 번역기를 거쳐야 한다.
- **하단 화면**: `GameActivity`(게임 엔진과 같은 `:native` 프로세스)가 `DashHost`로 `DashPresentation`을 띄운다.
  그림 파일 위치는 실행 중인 패키지 이름에서 정한다(`/sdcard/Android/data/<패키지>/files/dash_cache`).
- **한글 런처**: `launcher/localization/ko_ui_text.cpp`에 런처 문장 1,601개를 더했다. 메뉴·자막을 한국어로 고르면
  런처도 한국어가 된다. 한글은 시스템의 Noto Sans CJK(KR)를 FreeType으로 Roboto에 합쳐 그린다.

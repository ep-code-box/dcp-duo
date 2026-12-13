# 인계: 던전 보조 기능 (자동 열기 · 룬워드) — Retroid Pocket Duo 안드로이드 판

작성 2026-12-07. 이 문서만 읽고 이어서 작업할 수 있게 적었다. 안드로이드 이식 전반은 [README.md](README.md).

## 0. 한 줄 요약

`src/dungeon_assist.c`에 두 기능을 구현했고 빌드는 통과했다. 하지만 **실기에서 한 번도 돌려보지 않았다.** 다음 할 일은 실기 설치 → 로그로 판정 → 틀린 가정 고치기.

## 1. 목표 (사용자 요청)

1. **자동 열기**: 던전에서 닫힌 상자·문을 자동으로 연다.
   - 게임에서는 포인터로 가리키고 누르면 도둑 라니가 가서 연다. 그 동작을 대신한다.
2. **룬워드**: 룬 창이 열리면 듀오 하단 화면에 만들 수 있는 룬워드를 띄운다. **사용자가 원하는 조합을 누를 때만** 필요한 룬을 자동 입력해 발동한다. 시간 경과로 임의의 조합을 선택하지 않는다.
3. (나중) 요리: 가진 재료로 만들 수 있는 요리 목록 + 1P부터 자동 조리·먹기. `src/ai_cooking*` 위에 만든다. **아직 손 안 댐.**

사용자 작업 규칙 (반드시 지킬 것):
- 안내와 설명은 한국어로 한다.
- 승인된 작업은 단계마다 다시 묻지 않는다.
- 한 가지 방법을 끝까지 확인한 뒤에야 다른 방법으로 넘어간다.
- 기능은 적고 단순하게, 옵션은 늘리지 않는다.
- 실기 설치 규칙:
  - 설치 전에 세이브를 백업한다.
  - `adb install -r --no-incremental`로 설치한다.
  - **설치 직후 강제 종료(am force-stop) 금지.** 예전에 세이브가 날아간 원인이다.

## 2. 상태

| 항목 | 상태 |
|---|---|
| 코드 | `src/dungeon_assist.{c,h}` 신규, 연결 4곳 (아래), 커밋 안 함 |
| 빌드 | `build-android/dcp-android.apk` 2026-12-07 16:52, 오류·경고 없음 |
| 실기 | **미검증**. 기기 미연결 상태에서 작업함 |
| 브랜치 | `android` (saulob/dragons-crown-pro-pc 포크). 이식 작업 전체가 아직 커밋 안 된 상태(62 files changed + 미추적 다수) |

> 이전 실기 로그(`build-android/cur.log`)는 이 기능이 들어가기 전 빌드로 찍은 것이다. 던전에 들어간 기록도 없다.

## 3. 바꾼 파일

| 파일 | 내용 |
|---|---|
| `src/dungeon_assist.h/.c` | 두 기능 본체. 모든 게임 접근은 게임 스레드(플레이어 틱)에서 한다 |
| `src/dungeon_objects.c` | 빌드 확인 성공 시 `dungeon_assist_set_image(image_base)` 호출 |
| `src/character_highlight.cpp` | `character_highlight_observe_local_unit`에서 로컬 1P 슬롯이면 `dungeon_assist_tick(unit, slot)` |
| `src/runtime_pad.c` | 패드 0 합성 끝에서 `dungeon_assist_pad_phase()`: 1=손가락만 올려둠, 2=손가락+`BTN_TOUCHPAD` |
| `gpu/shim/dcp_dash.cpp` | 던전 탭: 룬워드 버튼(`RuneSection`), 자동 열기 켜기/끄기 버튼 + 상태, 오브젝트 표. 룬 창이 열리면 던전 탭으로 자동 전환 |
| `CMakeLists.txt` | `DCP_MAIN_SOURCES`에 `src/dungeon_assist.c` 추가 |

호출 경로: 치트 훅의 플레이어 관찰자 → `runtime_cheat_observe_player` → `character_highlight_observe_unit` → `character_highlight_observe_local_unit` → `dungeon_objects_observe_unit` + `dungeon_assist_tick`.
- 오프라인에서는 치트 훅이 켜져 있어서 매 프레임 불린다. 로그 `Cheats: 26/26 hooks`로 확인했다.
- **온라인 플레이에서는 치트 훅이 꺼진다.** 그때는 party_hook 경로로만 불린다.

## 4. 대상 빌드와 주소

- 대상: **CUSA10209-1.00만** 지원한다.
- 빌드 확인 방법:
  - `dungeon_objects_set_image`: 이미지 `0x7945c8`에 `"DcTreasureBox"`가 있는지 본다.
  - `dungeon_assist_set_image`: 아래 함수들의 첫 바이트를 대조한다.
  - 하나라도 다르면 기능 전체를 끈다(`Dungeon Assist: ... off`).
- 모든 주소는 **이미지 오프셋**이다. 게임 메모리 이미지의 베이스 = 0.

### 4.1 자동 열기 (포인터)

| 무엇 | 주소/오프셋 | 근거 |
|---|---|---|
| 유닛 → 액터 → 월드 | unit `+0x1e0` → actor `+0x998` → world | dungeon_objects와 같음. ai_cooking의 `owner_units`와도 같음 |
| 슬롯별 커서 액터 | world `+0x1a0 + slot*0x20` | ai_cooking `units_cursors/cursor_stride` |
| 커서 컨트롤러 | cursor `+0x9b8`, vtable `0xb55898` (DcAI_SysObj_Cursor, 생성자 `0x399090`) | |
| 포인터 위치·속도 | controller `+0xabc/+0xac0`, `+0xac4/+0xac8` | 갱신 `0x39a3b1`~`0x39a3ee` |
| 위치 → 액터 좌표 | `0x56f5e0(out, layerA, layerB, &point)` → actor `+0x3f0/+0x3f4` | 컨트롤러가 **매 프레임 덮어쓴다**. 액터 `+0x3f0`에 직접 써도 소용없음 |
| 레이어 번호 | `0x28/0x29 + ctx[+0x74]*0x2b`, ctx = controller vfunc `+0xd0` | `0x7d0a0` |
| 대상 좌표 | obj `+0x3f0` + hit `+0x2c00/+0x2c04`, z(`+0x3f8`, `+0x2c08`)는 y에 더함 | ai_cooking 터치 판정과 같은 식 |
| 상자 열림 | TreasureBox `+0x38e1` bit0 | dungeon_objects.c 주석 |
| 오브젝트 클래스 vtable | dungeon_objects.c `kClasses` | |

- **방식**:
  1. `0x56f5e0`이 아핀 변환이다(출력 2 float, 원근 나눗셈 없음). 그래서 현재 점 P, P+(64,0), P+(0,64) 세 곳을 불러 야코비안을 구하고 역변환한다.
  2. 대상 위에 액터가 오도록 컨트롤러 위치를 매 틱 쓰고, 속도는 0으로 한다.
  3. 패드 0에 손가락(960,471)을 두고 터치패드 클릭을 넣는다.
- **틱 일정** (`run_job`):

  | 틱 | 동작 |
  |---|---|
  | 0~8 | 포인터 고정 |
  | 3 | 액터가 대상에 닿았는지 확인. 48 넘게 빗나가면 중단 |
  | 3~4 | 손가락만 |
  | 5~8 | 손가락 + 클릭 |
  | 9~11 | 손가락만 |
  | 12 | 끝, 이후 90틱 쉼 |

- **대상 고르기** (`pick`, 20틱마다):
  - 종류: 상자(닫힌 것만), 철문, 가고일 문, 열쇠구멍, 관.
  - 범위: 플레이어 기준 |dx|≤800, |dy|≤500 안에서 가장 가까운 것.
  - 다시 시도: 상자는 최대 4번(360틱 간격), 나머지는 최대 2번(600틱 간격). 문 종류는 열림 판정을 모르기 때문이다.
  - 쉬는 경우: 룬 창이 열려 있을 때.

### 4.2 룬워드

| 무엇 | 주소/오프셋 | 근거 |
|---|---|---|
| 게임 / 파티(=게임 서버 객체) | unit vfunc `+0xd0` → game, game `+0x80` → party | character_highlight `SeatOf`, `0x2f3ec3` |
| 좌석 | party `+0xa8 + slot*0x23b0` | |
| 룬 창 찾기 | seat`+0x21d0` → holder; holder`+0x90` → table; table`+0x120 + seat[+0x21d8]*0x20` → player; player`+0x39e8` → 창 | RUNESTONE_ON 통지 처리 `0x2d0f0`~`0x2d14a` (`0x2c40a0` 표 조회) |
| 룬 창 vtable | `0xbfc768` (vt 시작 `0xbfc758`), 크기 `0x69c0`, 생성자 `0x4fbbd0`, 메뉴 팩토리 `0x4ae2a6` | |
| 상태 | 창 `+0xab` (0 여는 중, 1 표시, 2 **룬 받는 중**, 3 발동) | 상태 분기 `0x4fc4e0`, 표 `0x79e524` |
| 선택한 룬 | `+0x1a70[3]` 룬 번호, `+0x1a7c[3]` 출처, `+0x1a98` 개수 | AddRune `0x4fe5b0` |
| 이미 쓴 소지 룬 | `+0x64e4` 비트 | `0x4fd72e` |
| 비활성 룬 | grid = 창 `+0x1aa0`; grid `+0x4a44 \| +0x4a48` 비트면 못 씀 | `0x4898a0` |
| 룬 켜기 요청 | `0x328a0(party, -1, unit[+0xa70], rune, unit vfunc 0x150)` — RUNESTONE_ON_REQUEST(0x60d) | 창 안 클릭 `0x4fd7ba`, 비석 클릭 `0x2f3f1e` |
| 룬워드 표 | `0x6a7a70`, 21개 × `{id, r1, r2, r3}` (int32), 순서 무관 매칭 | `0x4b7f0` |
| 발동 요청 | RUNE_INVOKE_REQUEST(0x611) `0x32a40`, 상태 3 `0x4fda40`에서 자동 | 직접 부르지 않음 |

- 룬 번호 0..25 = A..Z. 텍스트 `CustomItem_KR` 2303~2328 "룬 스톤 A~Z"가 근거다.
- 21개 조합: LFS SFC TSK DBG THF DSB PAD TPI SOD TEB ECG EIS TTF CSW SBS PTF OTS DIE SOL GWS RMZ.
  - 17번 DIE는 챌린지 퀘스트 「해답【죽음】을 룬으로」와 맞는다.
- **방식**: 이미 고른 룬을 빼고 모자란 룬마다 두 가지를 한다. 창 안에서 소지 룬을 클릭할 때와 똑같다.
  1. `+0x64e4` 비트를 세운다.
  2. `0x328a0`을 부른다.
  - 게임 서버가 통지하면 `AddRune`이 칸을 채운다. 3개가 차면 게임이 스스로 표를 찾아 발동한다.
- 하단 화면에는 완성 가능한 단어만 버튼으로 나온다. 조건:
  - 고른 룬이 모두 그 단어에 들어 있다.
  - 나머지 룬이 사용 가능하다.
  - 같은 소지 룬을 두 번 쓰지 않는다.

## 5. 검증되지 않은 가정 (실기에서 확인할 것, 위험한 순서)

1. **터치패드 클릭 = 포인터 상호작용인가.** 마우스 코드(`dcp_mouse.c` 529행)가 클릭을 `BTN_TOUCHPAD`로 보내는 것에 기댔다.
   - 손가락 없이 누르면 `touch_click`이 왼쪽(480,471)에 터치를 만든다. 이 경우 다른 기능(왼쪽 터치패드 누름)이 될 수 있다.
   - 그래서 중앙에 손가락을 먼저 둔다.
2. **컨트롤러 위치에 직접 써도 컨트롤러가 받아들이는가.**
   - 클램프나 내부 목표값이 따로 있을 수 있다. 로그 `off by N`으로 판정한다.
   - 실패하면 대안이 있다: 오른쪽 스틱을 패드에 넣어 포인터를 몰고 가는 폐루프 제어. y 부호는 실측해야 한다.
3. **룬 창 경로**(`+0x21d0` → `+0x90` → `+0x120`표 → `+0x39e8`). 로그 `rune chain ... vtable X (expected 0xbfc768)`로 바로 판정한다.
   - 다르면 대안이 있다: 룬 창 vtable 슬롯 28(`0xbfc848`, 상태 함수)을 호스트 함수로 바꿔서 창 포인터를 직접 받는다.
   - 이때는 `dcp_android_host_callable`로 감싸야 한다. 쓰는 시점은 로더의 재배치 이후, protect 이전이다.
4. **창 그리드 인덱스 = 룬 번호인가.** 창 안 클릭(`0x4fd6f7`)이 `+0x6744` 인덱스를 룬 번호 자리로 보낸다. 그래서 같다고 봤다.
5. `0x328a0`의 마지막 인자(unit vfunc `0x150`)가 같은 의미인가. 비석 클릭 경로와 같은 객체 종류라고 가정했다.
6. 문 종류의 열림 판정은 없다. 상태 바이트 `+0x103`의 변화로 찾을 수 있다. 로그에 `status`가 찍힌다.

## 6. 실기 확인 절차

```bash
adb devices
```
- 세이브 백업: `/sdcard/Android/data/dev.dcpsrc.android/files/user/`를 pull. 로컬 백업 폴더는 `~/Code/dcp-android-backups/날짜/`.
- 설치 (설치 직후 강제 종료 금지):
```bash
adb install -r --no-incremental /Users/lastep/Code/dcp-pc/build-android/dcp-android.apk
```
- 로그: `/sdcard/Android/data/dev.dcpsrc.android/files/logs/`. `Dungeon Assist:`, `Dungeon objects:` 줄을 본다.

판정표:

| 로그 | 뜻 |
|---|---|
| `Dungeon Assist: ready (rune words read)` | 시작 OK |
| `new stage ... pointer found (... controller vtable 0xb55898, layers 40/41)` | 커서 찾기 OK |
| `Auto Open: 보물상자...` → `... off by N` | N ≤ 48이면 포인터 이동 OK. 크면 가정 2가 틀린 것 |
| `clicked TreasureBox` 뒤 라니가 감 / `Dungeon objects:`에서 상자 열림 | 가정 1 OK |
| `rune chain: ... vtable 0xbfc768 (expected 0xbfc768)` | 룬 창 찾기 OK |
| `rune word N: sent k rune(s)` → 게임에서 발동 | 2번 OK |

- 테스트 장소:
  - 상자: 첫 던전의 상자 방.
  - 룬: 비석이 있는 스테이지(예: 루카인의 탑 퀘스트, 잊혀진 성역).

## 7. 빌드

```bash
cd /Users/lastep/Code/dcp-pc && android/build-native.sh 2>&1 | tee build-android.log
```
```bash
cd /Users/lastep/Code/dcp-pc && android/build-apk.sh
```
- 의존성: `../dcp-android-deps`(NDK r28, Box64 v0.4.5-2 + `box64-embed.patch`).
- 안드로이드에서 게스트 함수를 부르는 방법:
  - 게스트 함수 포인터를 그대로 C 함수처럼 부른다. 첫 명령 실행 오류를 `dcp_android_fault`가 받아 Box64 트램펄린으로 넘긴다.
  - 게임 스레드에서만 해야 한다.
  - `GUEST_HOOK_ABI`는 aarch64에서 비어 있다.

## 8. 역분석 도구

- 스크립트: `~/Code/dcp-android-assets/re_scripts/`. 모두 작업 폴더의 `image.bin`을 읽는다.
- 게임 이미지 꺼내기:
```bash
python3 extract_image.py ~/Code/dcp-android-backups/20261206/dcpport-files/image/CUSA10209-1.00/boot.bin
```
- 도구 목록:
  - `xref.py`: RIP 상대 lea/mov와 call rel32 색인 → `xref.pkl`. 코드 범위는 0~0x638000.
  - `dz.py ADDR [N]`: capstone 디스어셈블. RIP 참조 문자열을 함께 표시한다.
  - `fn.py ADDR...`: 함수 시작 찾기(`push rbp; mov rbp,rsp`).
  - `owner.py ADDR...`: 그 함수 포인터가 있는 vtable 위치와 직접 호출자.
  - `vcall.py OFF`: `call [reg+OFF]` 가상 호출 위치.
- 게임 텍스트·텍스처: `~/Code/dcp-android-assets/dash/text/*.json` (`tools/dash_assets.py`로 생성). 룬 글자 텍스처는 `png/Rune00/`.

## 9. 다음 작업 후보

1. 실기 판정 (6절). 틀린 가정만 5절의 대안으로 고친다.
2. 룬워드 버튼에 이름과 효과를 표시한다. 지금은 글자 조합만 나온다.
   - 이름과 효과는 게임 텍스트 시트에서 아직 못 찾았다. 연구 기록 화면이 이미지일 가능성이 있다.
3. 문 종류 열림 판정을 넣어서 헛클릭을 없앤다.
4. 요리 기능(1절 3번).

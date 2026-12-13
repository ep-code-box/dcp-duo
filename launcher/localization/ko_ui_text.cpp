// The in-game Options and Cheats menus in Korean, keyed by the English string the menu draws (same format as
// pt_br_ui_text.cpp). Used when text_language is korean.
namespace dcp::localization {

extern const char kKoUiTextTsv[];

const char kKoUiTextTsv[] = R"KO(OPTIONS	옵션
Display	화면
Graphics	그래픽
Gameplay	게임플레이
Trophies	트로피
Online	온라인
Controls	조작
Cheats	치트
Window size, Monitor and Graphics card are launcher-only: change them before pressing Play.	창 크기, 모니터, 그래픽 카드는 런처에서만 바꿀 수 있습니다. 플레이를 누르기 전에 바꾸세요.
Renderer, render resolution and texture filtering apply after a restart.	렌더러, 렌더 해상도, 텍스처 필터링은 다시 시작한 뒤에 적용됩니다.
Language and Arachnophobia Safe Mode are launcher-only.	언어와 거미 공포증 안전 모드는 런처에서만 바꿀 수 있습니다.
Changes apply at once. The Trophy Key and the trophy list are on the launcher's Trophies page.	바로 적용됩니다. 트로피 키와 트로피 목록은 런처의 트로피 페이지에 있습니다.
Online name, friends and friend requests are managed in the launcher.	온라인 이름, 친구, 친구 요청은 런처에서 관리합니다.
Keyboard bindings, port hotkeys and controller prompts are launcher-only.	키보드 설정, 포트 단축키, 컨트롤러 표시는 런처에서만 바꿀 수 있습니다.
Session only: nothing here is saved to the launcher.	이번 실행에만 적용됩니다. 런처에는 저장되지 않습니다.
Some changes apply after a restart.	일부 변경은 다시 시작한 뒤에 적용됩니다.
(restart)	(재시작)
Applies after a restart.	다시 시작한 뒤에 적용됩니다.
D-pad / Arrows  Select	방향키  선택
Change	변경
Page	페이지
Back	뒤로
Off	끔
On	켬
Hold	누르는 동안
Always On	항상 켬
Game Default	게임 기본값
English	영어
Japanese	일본어
Hidden	숨김
Shown	표시
Auto (Recommended)	자동 (권장)
Vulkan 1.2 (Experimental)	Vulkan 1.2 (실험적)
Vulkan 1.1 (Experimental)	Vulkan 1.1 (실험적)
OpenGL (Experimental)	OpenGL (실험적)
Direct3D 11 (Experimental)	Direct3D 11 (실험적)
Native (1080p)	원본 (1080p)
16:9 Original	16:9 원본
21:9 Ultrawide	21:9 울트라와이드
32:9 Super Ultrawide	32:9 슈퍼 울트라와이드
Original (Default)	원본 (기본)
Stable	안정
Follow Player	플레이어 추적
Dynamic (Default)	동적 (기본)
Windowed	창 모드
Borderless Fullscreen	테두리 없는 전체 화면
Letterbox	레터박스
Stretch	늘리기
Game	게임
60 FPS (Original)	60 FPS (원본)
Unlimited	무제한
Top Right	오른쪽 위
Top Left	왼쪽 위
Top Center	위 가운데
Bottom Right	오른쪽 아래
Bottom Left	왼쪽 아래
Bottom Center	아래 가운데
Bronze	브론즈
Silver	실버
Gold	골드
Platinum	플래티넘
All Four	네 가지 모두
Display mode	화면 모드
Borderless Fullscreen fills the monitor. F11 also switches it.	테두리 없는 전체 화면은 모니터 전체를 채웁니다. F11로도 바꿀 수 있습니다.
VSync	수직 동기화
On prevents tearing. Off allows it, for the lowest latency and G-Sync/FreeSync.	켜면 화면 찢김을 막습니다. 끄면 찢김이 생길 수 있지만 지연이 가장 낮고 G-Sync/FreeSync를 쓸 수 있습니다.
Aspect Ratio	화면 비율
The shape the game renders in. The saved window width follows it.	게임이 그려지는 화면 비율입니다. 저장된 창 너비도 이 비율을 따릅니다.
True Ultrawide	진짜 울트라와이드
Experimental. Expands gameplay beyond 16:9. Some scenes may show unintended background elements. Available with 21:9 and 32:9.	실험 기능입니다. 플레이 화면을 16:9보다 넓게 확장합니다. 일부 장면에서 의도하지 않은 배경이 보일 수 있습니다. 21:9와 32:9에서 쓸 수 있습니다.
Camera Mode	카메라 모드
Original keeps the game's camera. Stable smooths small camera movements and zoom changes. Follow Player keeps the camera on your character, also online; with several players on this PC the screen stays shared. Scripted scenes keep their own camera.	원본은 게임의 카메라를 그대로 씁니다. 안정은 작은 카메라 움직임과 확대 변화를 부드럽게 합니다. 플레이어 추적은 온라인에서도 내 캐릭터에 카메라를 맞춥니다. 이 PC에서 여럿이 하면 화면은 함께 씁니다. 연출 장면은 자체 카메라를 씁니다.
Camera Zoom	카메라 확대
Dynamic keeps the game's automatic zoom. A percentage fixes the world's size against the game's single-player view: lower values show more of the stage, higher values show characters larger. Small rooms and the stage's edges can hold the view closer. The HUD does not change.	동적은 게임의 자동 확대를 그대로 씁니다. 퍼센트는 1인 플레이 화면을 기준으로 세계의 크기를 고정합니다. 낮을수록 스테이지가 더 넓게 보이고 높을수록 캐릭터가 크게 보입니다. 좁은 방과 스테이지 가장자리에서는 화면이 더 가까워질 수 있습니다. HUD는 바뀌지 않습니다.
Renderer	렌더러
Auto picks the best renderer and Vulkan version. Vulkan 1.3 is the standard renderer; Vulkan 1.2 and 1.1 are experimental modes for older cards and drivers, can be slower and need specific hardware features. OpenGL is experimental and renders only part of the game.	자동은 가장 좋은 렌더러와 Vulkan 버전을 고릅니다. Vulkan 1.3이 표준 렌더러이고, Vulkan 1.2와 1.1은 오래된 그래픽 카드와 드라이버를 위한 실험 모드로 더 느릴 수 있고 특정 하드웨어 기능이 필요합니다. OpenGL은 실험적이며 게임의 일부만 그립니다.
Render resolution	렌더 해상도
The resolution the game renders at. It is separate from the window size: the picture is scaled to the window. 1440p and above need a powerful graphics card.	게임이 그려지는 해상도입니다. 창 크기와는 별개이며 화면은 창에 맞게 늘어납니다. 1440p 이상은 성능이 좋은 그래픽 카드가 필요합니다.
Presentation	화면 맞춤
How the picture fits a window or display with a different aspect ratio.	화면 비율이 다른 창이나 디스플레이에 그림을 맞추는 방식입니다.
Upscaling	업스케일링
Enlarges the picture to a bigger window with AMD FidelityFX Super Resolution 1.	AMD FidelityFX Super Resolution 1로 그림을 더 큰 창에 맞게 키웁니다.
Sharpening	선명도
Sharpens the final picture (AMD RCAS), alone or together with FSR 1 in a bigger window.	최종 화면을 선명하게 합니다(AMD RCAS). 단독으로 쓰거나 더 큰 창에서 FSR 1과 함께 씁니다.
Sharpening strength	선명도 강도
How strong the sharpening is.	선명도를 얼마나 강하게 할지 정합니다.
Anti-aliasing	안티앨리어싱
SMAA smooths jagged edges on the finished picture, at a small cost in speed.	SMAA가 완성된 화면의 계단 현상을 부드럽게 합니다. 속도가 조금 떨어집니다.
Texture filtering	텍스처 필터링
Sharper textures seen at an angle. Game uses the game's own filtering.	비스듬히 보이는 텍스처를 더 선명하게 합니다. '게임'은 게임 자체의 필터링을 씁니다.
Skip Intro	인트로 건너뛰기
Skips startup logos and the opening movie, then starts at the title screen.	시작 로고와 오프닝 영상을 건너뛰고 타이틀 화면에서 시작합니다.
Voice Language	음성 언어
The language of every spoken voice: characters, NPCs, enemies and the narrator. Each keeps its own voice. Menu & Subtitles do not change.	캐릭터, NPC, 적, 내레이터까지 모든 음성의 언어입니다. 각자 자기 목소리를 유지합니다. 메뉴와 자막은 바뀌지 않습니다.
Japanese Menu Buttons	일본판 메뉴 버튼
Swaps Confirm and Cancel in the menus, as in the Japanese release. Combat controls do not change.	일본판처럼 메뉴에서 확인과 취소 버튼을 바꿉니다. 전투 조작은 바뀌지 않습니다.
Controller Rumble	컨트롤러 진동
Off disables controller vibration.	끄면 컨트롤러 진동이 꺼집니다.
Mouse Controls	마우스 조작
Enables mouse buttons, wheel and pointer controls during gameplay.	플레이 중 마우스 버튼, 휠, 포인터 조작을 켭니다.
Pointer Control Mode	포인터 조작 방식
Hold moves the game's pointer while the Pointer Control button is held. Always On moves it whenever the mouse is free for gameplay, which suits a trackpad.	'누르는 동안'은 포인터 조작 버튼을 누르고 있는 동안만 게임 포인터를 움직입니다. '항상 켬'은 마우스가 게임에 쓰이지 않을 때 항상 움직이며 트랙패드에 알맞습니다.
Mouse Sensitivity	마우스 감도
Controls how fast mouse movement moves the game's pointer.	마우스를 움직일 때 게임 포인터가 얼마나 빨리 움직일지 정합니다.
Frame rate	프레임 레이트
60 FPS is the original game rate. 120 and faster draw extra frames between the game's own on supported game builds; game speed and animation timing do not change. 90 shows the last frame again.	60 FPS가 게임 원래 속도입니다. 지원되는 게임 버전에서 120 이상은 게임 자체 프레임 사이에 추가 프레임을 그립니다. 게임 속도와 애니메이션 타이밍은 바뀌지 않습니다. 90은 마지막 프레임을 한 번 더 보여 줍니다.
Frame rate in title	제목 표시줄에 프레임 레이트
Shows the frame rate in the window title.	창 제목에 프레임 레이트를 표시합니다.
Render resolution in title	제목 표시줄에 렌더 해상도
Shows the game's render resolution in the window title.	창 제목에 게임의 렌더 해상도를 표시합니다.
Frame counter	프레임 카운터
Shows the frame rate and frame time in a corner of the game. F2 also switches it for this session.	게임 화면 구석에 프레임 레이트와 프레임 시간을 표시합니다. F2로도 이번 실행에서 켜고 끌 수 있습니다.
Menu size	메뉴 크기
Size of this Options menu: its text and rows. Open it with F1 or L3 + R3.	이 옵션 메뉴의 글자와 줄 크기입니다. F1 또는 L3 + R3로 엽니다.
Story Skip Offer	스토리 건너뛰기 제안
Offers the game's built-in story skip when creating a new character.	새 캐릭터를 만들 때 게임에 내장된 스토리 건너뛰기를 제안합니다.
Tutorial Skip Offer	튜토리얼 건너뛰기 제안
Lets new characters choose whether to begin the tutorial.	새 캐릭터가 튜토리얼을 시작할지 고를 수 있게 합니다.
Unlock Gallery	갤러리 해금
Unlocks all Gallery content while enabled without changing save progress.	켜 두는 동안 세이브 진행 상황은 바꾸지 않고 갤러리의 모든 내용을 엽니다.
Enable Boss Battle	보스 배틀 켜기
Adds Boss Battle to the Dragon's Haven Inn menu, after Report adventurers. Applies the next time the Inn menu opens. Fights there never change campaign progress. Online, only the host needs this option.	용의 천국정 메뉴의 '모험의 기록' 뒤에 보스 배틀을 추가합니다. 다음에 여관 메뉴를 열 때 적용됩니다. 여기서의 전투는 캠페인 진행에 영향을 주지 않습니다. 온라인에서는 방장만 이 옵션이 필요합니다.
Unlock Labyrinth of Chaos	혼돈의 미궁 해금
Opens the Labyrinth of Chaos as soon as the Stables are available. Floors, rewards and progress stay the game's own.	마구간을 쓸 수 있게 되는 즉시 혼돈의 미궁을 엽니다. 층, 보상, 진행은 게임 원래대로입니다.
Unlock Ultimate + Tower of Mirages	얼티밋 + 신기루의 탑 해금
Lets the Temple change the difficulty to Ultimate as soon as the Stables are available. On Ultimate, the Stables lead to the Tower of Mirages. Nothing is marked as cleared. A character on Ultimate stays on it when this is turned Off: change back to Normal at the Temple first.	마구간을 쓸 수 있게 되는 즉시 신전에서 난이도를 얼티밋으로 바꿀 수 있게 합니다. 얼티밋에서는 마구간이 신기루의 탑으로 이어집니다. 클리어로 표시되는 것은 없습니다. 이 옵션을 꺼도 얼티밋인 캐릭터는 그대로 얼티밋입니다. 먼저 신전에서 노멀로 되돌리세요.
AI Companion Cooking	AI 동료 요리
Allow AI-controlled companions to prepare and serve food during cooking camps.	요리 야영에서 AI가 조종하는 동료가 요리를 만들고 내어 놓을 수 있게 합니다.
Trophy Notifications	트로피 알림
Shows a notification with the trophy's icon, name and grade when you earn one.	트로피를 얻으면 아이콘, 이름, 등급이 담긴 알림을 표시합니다.
Notification Position	알림 위치
The corner or edge of the screen where trophy notifications appear.	트로피 알림이 나타나는 화면의 구석 또는 가장자리입니다.
Notification Duration	알림 표시 시간
How long each trophy notification stays on screen, including its animation.	트로피 알림이 애니메이션을 포함해 화면에 머무는 시간입니다.
Notification Size	알림 크기
The size of trophy notifications.	트로피 알림의 크기입니다.
Notification Sound	알림 소리
Plays a short chime when a trophy notification appears.	트로피 알림이 나타날 때 짧은 알림음을 냅니다.
Notification Volume	알림 음량
The chime's volume, separate from the game's own volume.	알림음의 음량입니다. 게임 자체 음량과는 별개입니다.
Test Trophy Notification	트로피 알림 시험
Shows a sample notification and its sound. Left and right choose the grade; A or Enter shows it. Nothing is unlocked or saved.	예시 알림과 소리를 보여 줍니다. 좌우로 등급을 고르고 A 또는 Enter로 표시합니다. 해금되거나 저장되는 것은 없습니다.
Options menu	옵션 메뉴
Cheats menu	치트 메뉴
Comms Wheel	의사소통 휠
Exit Game	게임 종료
Ping (Online Play)	핑 (온라인 플레이)
Infinite Health	무한 체력
Freezes local human players' current health	이 기기의 사람 플레이어 현재 체력을 고정합니다
Infinite Ally Health	동료 무한 체력
Freezes AI allies' current health	AI 동료의 현재 체력을 고정합니다
Infinite Mana	무한 마나
Prevent mana from decreasing when casting spells	마법을 쓸 때 마나가 줄지 않게 합니다
Infinite Ally Mana	동료 무한 마나
Prevent AI allies' mana from decreasing when casting spells	AI 동료가 마법을 쓸 때 마나가 줄지 않게 합니다
Infinite Lives	무한 목숨
Prevent remaining lives from decreasing	남은 목숨이 줄지 않게 합니다
Infinite Durability	무한 내구도
Prevent equipped gear from losing durability	장착한 장비의 내구도가 줄지 않게 합니다
Infinite Ally Durability	동료 무한 내구도
Prevent AI allies' equipped gear from losing durability	AI 동료가 장착한 장비의 내구도가 줄지 않게 합니다
Infinite Arrows	무한 화살
Prevent the Elf's arrows from decreasing	엘프의 화살이 줄지 않게 합니다
Infinite Skill Points	무한 스킬 포인트
Prevent skill points from decreasing when spent	스킬 포인트를 써도 줄지 않게 합니다
Infinite Skill Uses	무한 스킬 사용 횟수
Prevent equipped skill uses from decreasing when used	장착한 스킬의 사용 횟수가 줄지 않게 합니다
Infinite Items	무한 아이템
Prevent consumable items from decreasing when used	소비 아이템을 써도 줄지 않게 합니다
Infinite Ally Skill Uses	동료 무한 스킬 사용 횟수
Prevent AI allies' equipped skill uses from decreasing when used	AI 동료가 장착한 스킬의 사용 횟수가 줄지 않게 합니다
Infinite Ally Items	동료 무한 아이템
Prevent AI allies' consumable items from decreasing when used	AI 동료의 소비 아이템이 줄지 않게 합니다
Infinite Gold	무한 골드
Prevent gold from decreasing when spent	골드를 써도 줄지 않게 합니다
Add 100 Skill Points	스킬 포인트 100 추가
Add 1,000 Gold	골드 1,000 추가
Add	추가
Level Up (+1 Level)	레벨 업 (+1 레벨)
Fill Health	체력 가득 채우기
Fill Ally Health	동료 체력 가득 채우기
Set Low Health	체력 최소로 낮추기
Set Ally Low Health	동료 체력 최소로 낮추기
Experience Multiplier	경험치 배율
Multiplies the experience each award adds	경험치를 얻을 때마다 더해지는 양에 배율을 곱합니다
Damage Multiplier	데미지 배율
Multiplies the damage enemies take	적이 받는 데미지에 배율을 곱합니다
Movement Speed	이동 속도
Multiplies the normal movement speed	평소 이동 속도에 배율을 곱합니다
Damage Taken	받는 데미지
Scales the damage local human players take	이 기기의 사람 플레이어가 받는 데미지를 조절합니다
Runs once each time it is pressed. Nothing is saved.	누를 때마다 한 번 실행됩니다. 저장되는 것은 없습니다.
Cheats are not available for this game build.	이 게임 버전에서는 치트를 쓸 수 없습니다.
Cheats are disabled while Online Play is enabled	온라인 플레이를 켜 두는 동안에는 치트를 쓸 수 없습니다
Unavailable	사용 불가
)KO";

} // namespace dcp::localization

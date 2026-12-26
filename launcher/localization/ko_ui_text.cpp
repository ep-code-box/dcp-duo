// The launcher and the in-game Options and Cheats menus in Korean, keyed by the English string the menu draws (same format as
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
Online version mismatch	온라인 버전 불일치
You	나
Friend	친구
Host	호스트
This player is using an incompatible version of Dragon's Crown Pro PC.	이 플레이어는 호환되지 않는 Dragon's Crown Pro PC 버전을 쓰고 있습니다.
more friends are listed in the launcher.	명의 친구가 더 런처에 있습니다.
Press %s to run it.	%s 버튼으로 실행합니다.
Press %s to copy it.	%s 버튼으로 복사합니다.
%s or Enter	%s 또는 Enter
CHEATS	치트
F10 Close	F10 닫기
Not saved to the launcher	런처에는 저장되지 않음
30 FPS	30 FPS
90 FPS	90 FPS
120 FPS	120 FPS
144 FPS	144 FPS
165 FPS	165 FPS
240 FPS	240 FPS
D-pad  Select	방향키  선택
Keyboard: type, Backspace to erase, Enter = OK, Esc = cancel	키보드: 입력, Backspace로 지우기, Enter = 확인, Esc = 취소
Controller: %s = OK, %s = cancel	컨트롤러: %s = 확인, %s = 취소
Up/Down or D-pad: choose   Enter or %s: OK   Esc or %s: cancel	위/아래 또는 방향키: 선택   Enter 또는 %s: 확인   Esc 또는 %s: 취소
D-pad: choose   %s: OK   %s: cancel	방향키: 선택   %s: 확인   %s: 취소
Loading shader cache...	셰이더 캐시 불러오는 중...
Loading shader cache	셰이더 캐시 불러오는 중
Preparing graphics...	그래픽 준비 중...
The first start after an update takes longer.	업데이트 후 첫 실행은 시간이 더 걸립니다.
What other players see. It is changed in the launcher.	다른 플레이어에게 보이는 이름입니다. 런처에서 바꿉니다.
Online play is not active in this session; the log says why.	이번 실행에서는 온라인 플레이가 켜져 있지 않습니다. 이유는 로그에 있습니다.
The game has not connected to the online service yet.	게임이 아직 온라인 서비스에 연결되지 않았습니다.
Connecting to the online service...	온라인 서비스에 연결 중...
The friend list appears once the game has loaded it.	게임이 친구 목록을 불러오면 여기에 보입니다.
No friends yet.	아직 친구가 없습니다.
Play	플레이
About	정보
Check the game files and start playing.	게임 파일을 확인하고 플레이를 시작합니다.
Window, monitor, scaling and presentation.	창, 모니터, 크기 조절, 화면 표시.
Resolution, anti-aliasing and texture filtering.	해상도, 안티에일리어싱, 텍스처 필터링.
Frame rate readouts.	프레임 수 표시.
Optional gameplay modifiers	선택형 게임플레이 변경 옵션
Controller and keyboard.	컨트롤러와 키보드.
Play with others over the Internet: friends and the connection test.	인터넷으로 다른 사람과 플레이: 친구와 연결 테스트.
Your trophies on this PC.	이 기기의 트로피.
This port, and where your files and settings live.	이 포트 정보와 파일·설정이 저장되는 곳.
Enter  Play     Alt+F4  Quit     Ctrl+S  Save	Enter  플레이     Alt+F4  종료     Ctrl+S  저장
Save keeps the launcher settings. Play saves them and starts the game.	저장은 런처 설정을 저장합니다. 플레이는 저장한 뒤 게임을 시작합니다.
PC PORT   ·\s\s\s	PC 포트   ·\s\s\s
ANDROID PORT   ·\s\s\s	안드로이드 포트   ·\s\s\s
BY SAULOB	제작 SAULOB
Sponsor on GitHub	GitHub에서 후원
Sponsor the original	원작자 후원
Duo port blog	듀오판 블로그
Quit	종료
Save	저장
PLAY	플레이
Cancel	취소
OK	확인
Confirm	확인
Settings saved.	설정을 저장했습니다.
Could not save the settings.	설정을 저장하지 못했습니다.
Settings saved. Starting game...	설정을 저장했습니다. 게임을 시작합니다...
Ready to play	플레이 준비 완료
Game files needed	게임 파일이 필요합니다
Different version of Dragon's Crown Pro	다른 버전의 Dragon's Crown Pro
Could not read the game files	게임 파일을 읽지 못했습니다
Install the game from your own .pkg file.	직접 가진 .pkg 파일로 게임을 설치하세요.
Install a supported build from your own .pkg file.	직접 가진 .pkg 파일로 지원되는 버전을 설치하세요.
Check that the game folder can be read, then install again.	게임 폴더를 읽을 수 있는지 확인한 뒤 다시 설치하세요.
Game files	게임 파일
Select your own legally obtained Dragon's Crown Pro PKG, or an already extracted game folder (the one with eboot.bin, sce_module and sce_sys). Supported:\s	정당하게 구한 Dragon's Crown Pro PKG나, 이미 풀어 둔 게임 폴더(eboot.bin, sce_module, sce_sys가 있는 폴더)를 고르세요. 지원:\s
. The USA 1.01, Japanese 1.02 and 1.03 and Asia/Hong Kong 1.02 updates are installed over their respective 1.00 base packages. The game is prepared in the game folder next to the program (about 6 GB). The game itself is not included. Reinstalling keeps your saves and settings.	. 북미 1.01, 일본 1.02·1.03, 아시아/홍콩 1.02 업데이트는 각각의 1.00 기본 패키지 위에 설치합니다. 게임은 프로그램 옆 게임 폴더에 준비됩니다(약 6GB). 게임 자체는 포함되어 있지 않습니다. 다시 설치해도 세이브와 설정은 유지됩니다.
The game files are not ready: see the Play page.	게임 파일이 준비되지 않았습니다. 플레이 페이지를 보세요.
Wait for the installation to finish.	설치가 끝날 때까지 기다리세요.
Wait for the game file changes to finish.	게임 파일 변경이 끝날 때까지 기다리세요.
Wait for the current install to finish.	지금 진행 중인 설치가 끝날 때까지 기다리세요.
Run the Connection test on the Online page before playing online.	온라인 플레이 전에 온라인 페이지에서 연결 테스트를 하세요.
Connection test required	연결 테스트 필요
Reinstall game...	게임 다시 설치...
Install game...	게임 설치...
Install the game first	먼저 게임을 설치하세요
Could not start the game.\s	게임을 시작하지 못했습니다.\s
Could not start the game.	게임을 시작하지 못했습니다.
The saved Controller prompts or Arachnophobia Safe Mode could not be applied to the game files.	저장된 컨트롤러 표시나 거미 공포증 안전 모드를 게임 파일에 적용하지 못했습니다.
Open the launcher to change them, or see the log.	런처를 열어 바꾸거나 로그를 보세요.
. Install the game files first.	. 먼저 게임 파일을 설치하세요.
Install failed:\s	설치 실패:\s
No graphics card found	그래픽 카드를 찾지 못했습니다
Vulkan is not available on this system	이 시스템에서는 Vulkan을 쓸 수 없습니다
This system does not support Vulkan 1.1	이 시스템은 Vulkan 1.1을 지원하지 않습니다
Graphics card detection is off in software recovery mode	소프트웨어 복구 모드에서는 그래픽 카드 감지가 꺼집니다
Graphics card detection was skipped (it did not finish last time)	그래픽 카드 감지를 건너뛰었습니다(지난번에 끝나지 않았음)
Select your Dragon's Crown Pro package	Dragon's Crown Pro 패키지를 고르세요
Select your Dragon's Crown Pro extracted game folder	풀어 둔 Dragon's Crown Pro 게임 폴더를 고르세요
From PKG...	PKG에서...
From PKG file...	PKG 파일에서...
Select your Dragon's Crown Pro extracted update folder	풀어 둔 Dragon's Crown Pro 업데이트 폴더를 고르세요
Select your Dragon's Crown Pro update package	Dragon's Crown Pro 업데이트 패키지를 고르세요
Open the update folder with eboot.bin and sce_sys, then select it.	eboot.bin과 sce_sys가 있는 업데이트 폴더를 연 뒤 선택하세요.
Install update	업데이트 설치
Install game	게임 설치
Reinstall game	게임 다시 설치
Choose the game's PS4 package (.pkg), or the folder it was extracted to.	게임의 PS4 패키지(.pkg)나 그것을 풀어 둔 폴더를 고르세요.
Choose the update package (.pkg), or the folder it was extracted to.	업데이트 패키지(.pkg)나 그것을 풀어 둔 폴더를 고르세요.
Choose the save file or ZIP archive, or the folder that holds SAVE0.DAT.	세이브 파일이나 ZIP 압축 파일, 또는 SAVE0.DAT가 있는 폴더를 고르세요.
Install update...	업데이트 설치...
Installed versions	설치된 버전
Active version	사용 중인 버전
Switch to this version	이 버전으로 바꾸기
Remove this version	이 버전 지우기
Remove this version?	이 버전을 지울까요?
Cannot remove this version	이 버전은 지울 수 없습니다
{version} is required by the following installed updates:	{version} 버전은 아래 설치된 업데이트에 필요합니다:
Remove these updates first.	이 업데이트들을 먼저 지우세요.
Are you sure you want to remove {version}?	{version} 버전을 정말 지울까요?
Only this installed version will be removed.	설치된 이 버전만 지워집니다.
Your saves and settings will be kept.	세이브와 설정은 유지됩니다.
{version} will become the active version.	{version} 버전이 사용 중인 버전이 됩니다.
The launcher will return to Install game.	런처가 게임 설치 화면으로 돌아갑니다.
The remaining versions need to be reinstalled before you can play.	남은 버전은 다시 설치해야 플레이할 수 있습니다.
Wait for the current game files operation to finish.	지금 진행 중인 게임 파일 작업이 끝날 때까지 기다리세요.
Finish the current operation before choosing an installation source.	설치 원본을 고르기 전에 지금 작업을 마치세요.
Unset DCP_GAME_BUILD before removing a version.	버전을 지우기 전에 DCP_GAME_BUILD 설정을 해제하세요.
Close the game before removing a version	버전을 지우기 전에 게임을 닫으세요
Removing installed version...	설치된 버전 지우는 중...
Could not remove the installed version	설치된 버전을 지우지 못했습니다
Close programs using the game files and try again.	게임 파일을 쓰는 프로그램을 닫고 다시 해 보세요.
Version removed:\s	버전을 지웠습니다:\s
Base game.	기본 게임.
Update laid over the base game. It can be removed.	기본 게임 위에 덮은 업데이트. 지울 수 있습니다.
Complete package: the base game and the update in one. There is no separate update to remove.	완전판 패키지: 기본 게임과 업데이트가 하나로 되어 있습니다. 따로 지울 업데이트가 없습니다.
Not ready: install it again.	준비 안 됨: 다시 설치하세요.
Required by an installed update.	설치된 업데이트에 필요합니다.
A newer update is installed	더 새로운 업데이트가 설치되어 있습니다
This update is older than the installed one. Remove the installed update first to go back.	이 업데이트는 설치된 것보다 오래되었습니다. 되돌리려면 설치된 업데이트를 먼저 지우세요.
This game already contains this update	이 게임에는 이미 이 업데이트가 들어 있습니다
It was installed from a complete package that includes the update, so there is nothing to apply. Nothing was changed.	업데이트가 포함된 완전판 패키지로 설치했기 때문에 적용할 것이 없습니다. 아무것도 바꾸지 않았습니다.
The installed complete package is not ready	설치된 완전판 패키지가 준비되지 않았습니다
This version's folder holds a complete package that does not pass the check. Nothing was changed. Use Replace with update on the Play page to lay this update over the base game instead.	이 버전의 폴더에 있는 완전판 패키지가 검사를 통과하지 못했습니다. 아무것도 바꾸지 않았습니다. 이 업데이트를 기본 게임 위에 덮으려면 플레이 페이지의 업데이트로 교체를 쓰세요.
This is the base game package	기본 게임 패키지입니다
Install update needs an update package. Use Install game for the base game.	업데이트 설치에는 업데이트 패키지가 필요합니다. 기본 게임은 게임 설치를 쓰세요.
This is an update package	업데이트 패키지입니다
Install game needs the base game. Use Install update for an update package.	게임 설치에는 기본 게임이 필요합니다. 업데이트 패키지는 업데이트 설치를 쓰세요.
Update for another game version	다른 게임 버전용 업데이트
Install the matching game version before applying this update.	이 업데이트를 적용하기 전에 맞는 게임 버전을 설치하세요.
Another installation is running	다른 설치가 진행 중입니다
Another window or setup is changing the game files. Wait for it to finish, then try again.	다른 창이나 설치 과정이 게임 파일을 바꾸고 있습니다. 끝날 때까지 기다린 뒤 다시 해 보세요.
Close the game before changing the installed game versions.	설치된 게임 버전을 바꾸기 전에 게임을 닫으세요.
Close the game before switching the game version	게임 버전을 바꾸기 전에 게임을 닫으세요
Checking the installed version...	설치된 버전 확인 중...
Base game	기본 게임
To play the base game again, install its base package with Reinstall game. The complete package stays installed.	기본 게임을 다시 플레이하려면 게임 다시 설치로 기본 패키지를 설치하세요. 완전판 패키지는 설치된 채로 남습니다.
The active game is a complete package that already includes version\s	사용 중인 게임은 이미 다음 버전이 포함된 완전판 패키지입니다:\s
Replace the complete package with this update?	완전판 패키지를 이 업데이트로 교체할까요?
The complete package folder is replaced by the base game with this update laid over it, so the update can be removed later. The complete package stays in place until the new installation is ready and checked.	완전판 패키지 폴더가 기본 게임 위에 이 업데이트를 덮은 형태로 바뀌어, 나중에 업데이트를 지울 수 있게 됩니다. 새 설치가 준비되고 검사를 마칠 때까지 완전판 패키지는 그대로 남습니다.
Saves, settings and DLC are kept.	세이브, 설정, DLC는 유지됩니다.
This version is installed from a complete package. It can be replaced by the base game with this update laid over it.	이 버전은 완전판 패키지로 설치되었습니다. 기본 게임 위에 이 업데이트를 덮은 형태로 바꿀 수 있습니다.
Replace with update...	업데이트로 교체...
From extracted folder...	풀어 둔 폴더에서...
PS4 packages (*.pkg)	PS4 패키지 (*.pkg)
Borderless Fullscreen fills the monitor. F11 switches while playing.	테두리 없는 전체 화면은 모니터를 가득 채웁니다. 플레이 중 F11로 전환합니다.
Window size	창 크기
The game window's size in pixels in Windowed mode. The picture keeps its shape: other window shapes get black bars.	창 모드에서 게임 창의 크기(픽셀)입니다. 화면 비율은 유지되며, 다른 모양의 창에는 검은 띠가 생깁니다.
Monitor	모니터
The display the game opens on.	게임이 열리는 디스플레이입니다.
(the game's own size)	(게임 원래 크기)
Display\s	디스플레이\s
 (not connected)	 (연결 안 됨)
 (primary)	 (주 모니터)
This game build renders at 16:9; the other aspect ratios are not available for it.	이 게임 버전은 16:9로 렌더링하므로 다른 화면 비율은 쓸 수 없습니다.
16:10	16:10
4:3	4:3
5:4	5:4
This game build's scene projection is not verified; True Ultrawide is not available for it.	이 게임 버전의 장면 투영은 검증되지 않아 트루 울트라와이드를 쓸 수 없습니다.
Original keeps the game's camera. Stable smooths small camera movements and zoom changes. Follow Player keeps the camera on your character, also online; with several players on this PC the screen stays shared. Scripted scenes keep their own camera. Also in the in-game Options menu (F1).	원본은 게임 카메라를 그대로 씁니다. 안정은 작은 카메라 움직임과 확대 변화를 부드럽게 합니다. 플레이어 따라가기는 온라인에서도 카메라를 내 캐릭터에 맞춥니다. 이 기기에서 여러 명이 플레이하면 화면은 함께 씁니다. 연출 장면은 자체 카메라를 씁니다. 게임 안 옵션 메뉴(F1)에도 있습니다.
Dynamic keeps the game's automatic zoom. A percentage fixes the world's size against the game's single-player view: lower values show more of the stage, higher values show characters larger. Small rooms and the stage's edges can hold the view closer. The HUD does not change. Also in the in-game Options menu (F1).	동적은 게임의 자동 확대를 그대로 씁니다. 퍼센트는 게임의 1인 플레이 화면을 기준으로 세계 크기를 고정합니다. 낮을수록 스테이지가 더 넓게 보이고, 높을수록 캐릭터가 크게 보입니다. 좁은 방이나 스테이지 끝에서는 더 가깝게 잡힐 수 있습니다. HUD는 바뀌지 않습니다. 게임 안 옵션 메뉴(F1)에도 있습니다.
Auto picks the best renderer and Vulkan version this system supports. Vulkan 1.3 is the standard renderer for modern graphics cards. Vulkan 1.2 and 1.1 are experimental modes for older graphics cards and drivers: they can be slower and still need specific hardware features, so not every Vulkan 1.2 or 1.1 card can run them. OpenGL is an experimental alternative that renders only part of the game's features. A choice other than Auto is used as is: when it cannot run, the game says what is missing. Takes effect the next time the game starts.	자동은 이 시스템이 지원하는 가장 좋은 렌더러와 Vulkan 버전을 고릅니다. Vulkan 1.3은 최신 그래픽 카드용 기본 렌더러입니다. Vulkan 1.2와 1.1은 오래된 그래픽 카드와 드라이버용 실험 모드입니다. 더 느릴 수 있고 특정 하드웨어 기능이 필요해서, 모든 Vulkan 1.2·1.1 카드에서 돌지는 않습니다. OpenGL은 게임 기능의 일부만 그리는 실험적 대안입니다. 자동이 아닌 선택은 그대로 쓰이며, 돌 수 없으면 게임이 무엇이 빠졌는지 알려 줍니다. 다음에 게임을 시작할 때 적용됩니다.
Auto picks the best renderer and Vulkan version this system supports. Vulkan 1.3 is the standard renderer for modern graphics cards. Vulkan 1.2 and 1.1 are experimental modes for older graphics cards and drivers: they can be slower and still need specific hardware features, so not every Vulkan 1.2 or 1.1 card can run them. OpenGL and Direct3D 11 are experimental alternatives that render only part of the game's features. A choice other than Auto is used as is: when it cannot run, the game says what is missing. Takes effect the next time the game starts.	자동은 이 시스템이 지원하는 가장 좋은 렌더러와 Vulkan 버전을 고릅니다. Vulkan 1.3은 최신 그래픽 카드용 기본 렌더러입니다. Vulkan 1.2와 1.1은 오래된 그래픽 카드와 드라이버용 실험 모드입니다. 더 느릴 수 있고 특정 하드웨어 기능이 필요해서, 모든 Vulkan 1.2·1.1 카드에서 돌지는 않습니다. OpenGL과 Direct3D 11은 게임 기능의 일부만 그리는 실험적 대안입니다. 자동이 아닌 선택은 그대로 쓰이며, 돌 수 없으면 게임이 무엇이 빠졌는지 알려 줍니다. 다음에 게임을 시작할 때 적용됩니다.
Graphics card	그래픽 카드
The graphics card the game found the last time it started.	지난번 게임 시작 때 찾은 그래픽 카드입니다.
Known after the game starts once	게임을 한 번 시작하면 알 수 있습니다
Vulkan driver	Vulkan 드라이버
Turnip	Turnip
System	시스템
Driver at the last start	지난번 시작 때 드라이버
What the game actually ran on the last time it started. Nothing is shown before the first start.	지난번 게임 시작 때 실제로 쓴 것입니다. 처음 시작하기 전에는 아무것도 표시되지 않습니다.
Not started yet	아직 시작 안 함
Vulkan version	Vulkan 버전
The Vulkan version the driver reported at the last start.	지난번 시작 때 드라이버가 알린 Vulkan 버전입니다.
Graphics at the last game start	지난번 게임 시작 때 그래픽
The Vulkan driver is chosen automatically: Turnip on supported Adreno GPUs, otherwise the system driver.	Vulkan 드라이버는 자동으로 고릅니다. 지원되는 Adreno GPU에서는 Turnip, 그 밖에는 시스템 드라이버입니다.
(not supported)	(지원 안 됨)
Auto uses %s on this graphics card.	자동은 이 그래픽 카드에서 %s 렌더러를 씁니다.
This graphics card cannot use %s. Missing: %s.	이 그래픽 카드는 %s 렌더러를 쓸 수 없습니다. 없는 기능: %s.
Auto uses OpenGL: no graphics card here can run the Vulkan renderer.	자동은 OpenGL을 씁니다. 여기 있는 그래픽 카드로는 Vulkan 렌더러를 돌릴 수 없습니다.
Selects which graphics card renders the game. If the selected card is no longer available, the first available card is used.	게임을 그릴 그래픽 카드를 고릅니다. 고른 카드를 더 이상 쓸 수 없으면 처음 찾은 카드를 씁니다.
Controls how the rendered image fits a window or display with a different aspect ratio.	렌더링된 화면이 비율이 다른 창이나 디스플레이에 어떻게 맞춰질지 정합니다.
Scaling and sharpening	크기 조절과 선명화
Enlarges the game's picture to a bigger window with AMD FidelityFX Super Resolution 1. It has no effect when the window is the size of the render resolution or smaller.	게임 화면을 AMD FidelityFX Super Resolution 1로 더 큰 창에 맞게 키웁니다. 창이 렌더 해상도와 같거나 작으면 효과가 없습니다.
FSR 1	FSR 1
Sharpens the final picture (AMD RCAS). It applies when the window is the size of the render resolution, or together with FSR 1 in a bigger window.	최종 화면을 선명하게 합니다(AMD RCAS). 창이 렌더 해상도와 같은 크기일 때, 또는 더 큰 창에서 FSR 1과 함께 쓸 때 적용됩니다.
This game build renders at its original size; the custom render resolutions are not available for it.	이 게임 버전은 원래 크기로 렌더링하므로 사용자 렌더 해상도를 쓸 수 없습니다.
480p	480p
720p	720p
1440p	1440p
1800p	1800p
4K	4K
SMAA smooths jagged edges on the finished picture, at a small cost in performance.	SMAA는 완성된 화면의 계단 현상을 부드럽게 합니다. 성능 부담은 작습니다.
SMAA	SMAA
Sharper textures on floors and walls seen at an angle. Game uses the game's own filtering.	비스듬히 보이는 바닥과 벽의 텍스처를 더 선명하게 합니다. 게임은 게임 자체 필터링을 씁니다.
Menu & Subtitles	메뉴·자막
Language used by game menus and subtitles.	게임 메뉴와 자막에 쓰는 언어입니다.
French	프랑스어
German	독일어
Italian	이탈리아어
Portuguese (Brazil)	포르투갈어(브라질)
Spanish	스페인어
Traditional Chinese	중국어 번체
Korean	한국어
The language of every spoken voice: your characters, resurrected and AI party members, NPCs, enemies and the narrator. Each keeps its own voice; only the language changes. Menu & Subtitles do not change. Game Default leaves the game's own choice. Applies at the next game start.	모든 음성의 언어입니다. 내 캐릭터, 부활시킨 동료와 AI 파티원, NPC, 적, 내레이터가 해당됩니다. 각자 목소리는 그대로이고 언어만 바뀝니다. 메뉴·자막은 바뀌지 않습니다. 게임 기본값은 게임 자체 설정을 따릅니다. 다음에 게임을 시작할 때 적용됩니다.
60 FPS is the original game rate. 30 shows every second frame. 120 and faster draw extra frames between the game's own on supported game builds: game speed, animation timing and online play stay as they were, and characters, scenery and the camera move more smoothly. 144 and 165 draw 120, Unlimited up to 240, as far as the display allows with VSync on. They need more CPU and GPU power. 90, and game builds without support, show the last frame again instead. Applies the next time the game starts.	60 FPS가 원래 게임 프레임입니다. 30은 한 프레임씩 건너 보여 줍니다. 120 이상은 지원되는 게임 버전에서 게임 프레임 사이에 프레임을 더 그립니다. 게임 속도, 애니메이션 타이밍, 온라인 플레이는 그대로이고 캐릭터, 배경, 카메라가 더 부드럽게 움직입니다. 144와 165는 120으로, 무제한은 수직 동기화가 켜진 상태에서 화면이 허용하는 만큼 최대 240으로 그립니다. CPU와 GPU 성능이 더 필요합니다. 90과 지원하지 않는 게임 버전에서는 대신 마지막 프레임을 한 번 더 보여 줍니다. 다음에 게임을 시작할 때 적용됩니다.
Shows the frame rate in the window title: Dragon's Crown Pro | FPS: 60.00	창 제목에 프레임 수를 표시합니다: Dragon's Crown Pro | FPS: 60.00
Shows the game's render resolution in the window title: Dragon's Crown Pro | 1920x1080	창 제목에 게임 렌더 해상도를 표시합니다: Dragon's Crown Pro | 1920x1080
Shows the frame rate and frame time in a corner of the game.	게임 화면 구석에 프레임 수와 프레임 시간을 표시합니다.
Arachnophobia Safe Mode	거미 공포증 안전 모드
Redraws the Giant Spider as two soft cream bodies with two orange eyes, with no legs or fangs. Gameplay does not change. It rewrites one picture file in the installed game archive (a few seconds, reversible); the change is kept across reinstalls.	거대 거미를 다리와 송곳니 없이 주황색 눈 두 개가 달린 부드러운 크림색 몸통 두 개로 다시 그립니다. 게임플레이는 바뀌지 않습니다. 설치된 게임 압축 파일 속 그림 파일 하나를 고쳐 씁니다(몇 초, 되돌릴 수 있음). 다시 설치해도 유지됩니다.
Offers the game's built-in story skip when creating a new character	새 캐릭터를 만들 때 게임에 들어 있는 스토리 건너뛰기를 제안합니다
Lets new characters choose whether to begin the tutorial	새 캐릭터가 튜토리얼을 시작할지 고를 수 있게 합니다
Allow overlay programs	오버레이 프로그램 허용
For programs that draw over games (recording, chat, store and performance overlays). On, PLAY starts the game as a separate program from this launcher, so they can attach to it cleanly. Off starts the game the usual way.	게임 위에 그리는 프로그램용입니다(녹화, 채팅, 스토어, 성능 오버레이). 켜면 플레이가 게임을 이 런처와 별도 프로그램으로 시작해서 그런 프로그램이 깔끔하게 붙을 수 있습니다. 끄면 평소대로 시작합니다.
At startup	시작할 때
Show this launcher	이 런처 보이기
Off starts the game directly. Hold Shift while starting to bring it back.	끄면 게임을 바로 시작합니다. 시작할 때 Shift를 누르고 있으면 다시 보입니다.
Off starts the game directly. Hold Shift while starting, or start the program with --launcher, to bring it back.	끄면 게임을 바로 시작합니다. 시작할 때 Shift를 누르고 있거나 --launcher로 실행하면 다시 보입니다.
Reset settings	설정 초기화
Put every setting back to its default.	모든 설정을 기본값으로 되돌립니다.
Reset all settings	모든 설정 초기화
Put every setting back to its default?	모든 설정을 기본값으로 되돌릴까요?
Settings reset to defaults.	설정을 기본값으로 되돌렸습니다.
Settings reset to defaults. Save or press Play to keep them.	설정을 기본값으로 되돌렸습니다. 유지하려면 저장하거나 플레이를 누르세요.
Press a key...  (Esc cancels)	키를 누르세요...  (Esc로 취소)
(none)	(없음)
Press F10 while playing to open the Cheats menu. Changes made there apply only to the current session. Meant for offline and local play.	플레이 중 F10을 누르면 치트 메뉴가 열립니다. 거기서 바꾼 것은 이번 실행에만 적용됩니다. 오프라인과 로컬 플레이용입니다.
Cheats are not available for\s	다음에서는 치트를 쓸 수 없습니다:\s
Controller	컨트롤러
Automatic: Xbox controllers work without setup.	자동: Xbox 컨트롤러는 설정 없이 동작합니다.
Controller prompts	컨트롤러 버튼 표시
The buttons the game's prompts show. Xbox rewrites the button pictures in the installed game archives (a few seconds, reversible); the change is kept across reinstalls.	게임 안내에 보이는 버튼입니다. Xbox는 설치된 게임 압축 파일 속 버튼 그림을 고쳐 씁니다(몇 초, 되돌릴 수 있음). 다시 설치해도 유지됩니다.
Xbox prompts are not available for this game build.	이 게임 버전에서는 Xbox 버튼 표시를 쓸 수 없습니다.
PlayStation (original)	PlayStation(원본)
Keyboard	키보드
Keyboard Player	키보드 플레이어
The player the keyboard plays. Auto shares Player 1 with the first controller, or plays it alone without one, and never takes a player from a controller. Player 1 to 4 keeps that player for the keyboard while another is free; controllers take the others. Disabled turns the keyboard off as a game controller; hotkeys, the Options menu and text entry keep working. Applies at the next game start.	키보드가 맡을 플레이어입니다. 자동은 첫 컨트롤러와 1P를 함께 쓰거나, 컨트롤러가 없으면 혼자 1P를 맡고, 컨트롤러의 플레이어를 뺏지 않습니다. 1P~4P를 고르면 다른 자리가 비어 있는 한 그 플레이어를 키보드가 맡고, 컨트롤러는 나머지를 맡습니다. 사용 안 함은 키보드를 게임 컨트롤러로 쓰지 않게 하며, 단축키, 옵션 메뉴, 글자 입력은 계속 됩니다. 다음에 게임을 시작할 때 적용됩니다.
Auto (Default)	자동(기본)
Player 1	1P
Player 2	2P
Player 3	3P
Player 4	4P
Disabled	사용 안 함
Controller Assignment	컨트롤러 배정
Chooses the player each connected controller plays. Auto keeps the automatic order. Controllers that Steam Input, DS4Windows or ViGEm add are listed like any other; set one to Disabled to leave it out. An assignment covers every controller of the same model, is kept while the controller is unplugged and applies at the next game start. A controller assigned to a player gets it even where Keyboard Player keeps it; the keyboard then shares that player.	연결된 컨트롤러마다 맡을 플레이어를 고릅니다. 자동은 자동 순서를 따릅니다. Steam Input, DS4Windows, ViGEm이 추가한 컨트롤러도 똑같이 목록에 나오며, 빼려면 사용 안 함으로 두세요. 배정은 같은 모델의 컨트롤러 전부에 적용되고, 연결이 끊긴 동안에도 유지되며, 다음에 게임을 시작할 때 적용됩니다. 플레이어가 배정된 컨트롤러는 키보드 플레이어가 그 자리를 맡고 있어도 그 플레이어를 가지며, 이때 키보드는 그 플레이어를 함께 씁니다.
Two controllers ask for the same player: the first one detected gets it, and the other takes a free player.	두 컨트롤러가 같은 플레이어를 원합니다. 먼저 감지된 쪽이 가지고, 다른 쪽은 빈 플레이어를 맡습니다.
identical controllers: Disabled covers all of them, a player goes to the first detected.	대의 같은 컨트롤러: 사용 안 함은 전부에 적용되고, 플레이어는 먼저 감지된 쪽이 가집니다.
saved for controllers that are not connected.	개가 연결되지 않은 컨트롤러용으로 저장되어 있습니다.
Detected controllers	감지된 컨트롤러
None. Connect a controller to assign it a player.	없음. 플레이어를 배정하려면 컨트롤러를 연결하세요.
Saved assignments	저장된 배정
Forget	지우기
Forget the assignments of controllers that are not connected?	연결되지 않은 컨트롤러의 배정을 지울까요?
Forgot the assignments of controllers that are not connected.	연결되지 않은 컨트롤러의 배정을 지웠습니다.
The list of saved assignments is full. Forget the ones that are not connected first.	저장된 배정 목록이 가득 찼습니다. 먼저 연결되지 않은 것을 지우세요.
Keyboard defaults	키보드 기본값
Puts the keyboard controls and the port hotkeys back to their defaults.	키보드 조작과 포트 단축키를 기본값으로 되돌립니다.
Reset to defaults	기본값으로 되돌리기
Put every key back to its default?	모든 키를 기본값으로 되돌릴까요?
Reset	초기화
Keys reset to defaults.	키를 기본값으로 되돌렸습니다.
Keyboard controls	키보드 조작
Port hotkeys	포트 단축키
Mouse	마우스
Used together with the keyboard and the controller while Mouse Controls is On. Each mouse button presses one control; choosing a control another button has moves it. Pointer Control hides the cursor and moves the game's pointer with the mouse; the interaction button then performs the pointer interaction.	마우스 조작이 켜져 있을 때 키보드, 컨트롤러와 함께 씁니다. 마우스 버튼마다 조작 하나를 누릅니다. 다른 버튼에 있는 조작을 고르면 그 조작이 옮겨 옵니다. 포인터 조작은 커서를 숨기고 마우스로 게임 포인터를 움직이며, 이때 상호작용 버튼이 포인터 상호작용을 합니다.
Mouse defaults	마우스 기본값
Puts the mouse buttons, wheel, Pointer Control Mode and pointer sensitivity back to their defaults.	마우스 버튼, 휠, 포인터 조작 방식, 포인터 감도를 기본값으로 되돌립니다.
Put every mouse control back to its default?	모든 마우스 조작을 기본값으로 되돌릴까요?
Mouse controls reset to defaults.	마우스 조작을 기본값으로 되돌렸습니다.
Pointer Control	포인터 조작
Pointer Interaction	포인터 상호작용
Choose the control this mouse button presses.	이 마우스 버튼이 누를 조작을 고르세요.
This button is Pointer Control. Pick another Pointer Control button below to use it for a control.	이 버튼은 포인터 조작입니다. 이 버튼을 다른 조작에 쓰려면 아래에서 다른 포인터 조작 버튼을 고르세요.
Also performs the pointer interaction while Pointer Control is active.	포인터 조작이 켜져 있는 동안 포인터 상호작용도 합니다.
This button is Pointer Interaction while Always On is selected. Pick another Pointer Interaction button below to use it for a control.	항상 켜기가 선택된 동안 이 버튼은 포인터 상호작용입니다. 이 버튼을 다른 조작에 쓰려면 아래에서 다른 포인터 상호작용 버튼을 고르세요.
Touchscreen	터치스크린
Touchscreen Mode	터치스크린 방식
PS4 Touchpad	PS4 터치패드
PS Vita Direct Touch	PS Vita 직접 터치
PS4 Touchpad moves the pointer by dragging your finger, like the touchpad of the PS4 version. PS Vita Direct Touch places the pointer where you touch the screen and a quick tap clicks there. Only physical touchscreens are affected, never a controller's touchpad. Applies at the next game start.	PS4 터치패드는 PS4판 터치패드처럼 손가락을 끌어 포인터를 움직입니다. PS Vita 직접 터치는 화면을 누른 곳에 포인터를 두고, 짧게 탭하면 그 자리를 클릭합니다. 실제 터치스크린에만 적용되고 컨트롤러 터치패드에는 적용되지 않습니다. 다음에 게임을 시작할 때 적용됩니다.
Steam Deck Trackpad	Steam Deck 트랙패드
Auto moves the game's pointer with the Steam Deck trackpad in Gaming Mode without holding Pointer Control, and the trackpad click is the Pointer Interaction. Off keeps ordinary mouse behavior, for a mouse plugged into the Steam Deck.	자동은 게이밍 모드에서 포인터 조작을 누르지 않아도 Steam Deck 트랙패드로 게임 포인터를 움직이고, 트랙패드 클릭이 포인터 상호작용이 됩니다. 끄면 Steam Deck에 꽂은 마우스를 위해 일반 마우스 동작을 유지합니다.
Auto	자동
Not used while Always On is selected. The button is kept for Hold.	항상 켜기가 선택된 동안에는 쓰지 않습니다. 버튼은 누르고 있기용으로 남겨 둡니다.
moved from	에서 옮겨 옴
Hold this button and move the mouse to control the game's pointer. Releasing it goes back to normal play.	이 버튼을 누른 채 마우스를 움직이면 게임 포인터를 조작합니다. 떼면 일반 플레이로 돌아갑니다.
While Pointer Control is active, this button performs the pointer interaction. It cannot be the same button as Pointer Control.	포인터 조작이 켜져 있는 동안 이 버튼이 포인터 상호작용을 합니다. 포인터 조작과 같은 버튼일 수 없습니다.
Pointer Control and Pointer Interaction need two different mouse buttons.	포인터 조작과 포인터 상호작용에는 서로 다른 마우스 버튼이 필요합니다.
Default	기본값
Wheel up	휠 위로
Wheel down	휠 아래로
The button a wheel step presses. Off by default.	휠 한 칸이 누를 버튼입니다. 기본은 꺼짐입니다.
Clear	지우기
Press a mouse button...  (Esc cancels)	마우스 버튼을 누르세요...  (Esc로 취소)
Left Mouse	마우스 왼쪽
Right Mouse	마우스 오른쪽
Middle Mouse	마우스 가운데
Mouse 4	마우스 4
Mouse 5	마우스 5
Click a key, then press the new one. Esc cancels. A key can be used for more than one control.	키를 클릭한 뒤 새 키를 누르세요. Esc는 취소입니다. 한 키를 여러 조작에 쓸 수 있습니다.
That key cannot be used.	그 키는 쓸 수 없습니다.
Left stick up	왼쪽 스틱 위
Left stick down	왼쪽 스틱 아래
Left stick left	왼쪽 스틱 왼쪽
Left stick right	왼쪽 스틱 오른쪽
Right stick up	오른쪽 스틱 위
Right stick down	오른쪽 스틱 아래
Right stick left	오른쪽 스틱 왼쪽
Right stick right	오른쪽 스틱 오른쪽
Cross (A)	× (A)
Circle (B)	○ (B)
Square (X)	□ (X)
Triangle (Y)	△ (Y)
L1	L1
R1	R1
L2	L2
R2	R2
L3	L3
R3	R3
D-pad up	방향키 위
D-pad down	방향키 아래
D-pad left	방향키 왼쪽
D-pad right	방향키 오른쪽
Options (Start)	OPTIONS (Start)
Touchpad left (Back)	터치패드 왼쪽 (Back)
Touchpad right	터치패드 오른쪽
Window mode	창 모드
Controller shortcuts	컨트롤러 단축키
Controller Exit Shortcut	컨트롤러 종료 단축키
Hold L1 + R1 + Options for 2 seconds to close the game. Applies at the next game start.	L1 + R1 + OPTIONS를 2초 누르면 게임을 닫습니다. 다음에 게임을 시작할 때 적용됩니다.
Controller Comms Wheel Shortcut	컨트롤러 커뮤니케이션 휠 단축키
Opens the Comms Wheel in online rooms. Bare D-pad Up stays normal game input unless D-pad Up is selected. Applies at the next game start.	온라인 방에서 커뮤니케이션 휠을 엽니다. 방향키 위만 고르지 않으면 방향키 위 단독 입력은 평소 게임 입력으로 남습니다. 다음에 게임을 시작할 때 적용됩니다.
View / Back + D-pad Up	View / Back + 방향키 위
L1 + D-pad Up	L1 + 방향키 위
R1 + D-pad Up	R1 + 방향키 위
D-pad Up	방향키 위
This open source PC port is maintained and developed in my free time. If you enjoy the project and would like to support its continued development, you can sponsor my work on GitHub.	이 오픈 소스 PC 포트는 제 여가 시간에 관리하고 개발합니다. 프로젝트가 마음에 들어 앞으로의 개발을 응원하고 싶다면 GitHub에서 후원할 수 있습니다.
Support is completely optional and helps support ongoing improvements and future projects.	후원은 완전히 선택이며, 꾸준한 개선과 다음 프로젝트에 도움이 됩니다.
Dragon's Crown Pro for PlayStation 4, running natively on this PC. The game itself is not included; it runs from the user's own copy.	PlayStation 4용 Dragon's Crown Pro를 이 기기에서 네이티브로 실행합니다. 게임 자체는 포함되어 있지 않으며, 사용자가 가진 게임으로 실행합니다.
Where the prepared game is read from.	준비된 게임을 읽는 위치입니다.
Open game folder	게임 폴더 열기
Saves and settings	세이브와 설정
Settings, saves and caches.	설정, 세이브, 캐시.
Open user folder	사용자 폴더 열기
Settings file	설정 파일
Launcher choices stored as plain text.	런처 선택 사항을 일반 텍스트로 저장한 파일입니다.
Show settings file	설정 파일 보기
Put the launcher and display settings back to their defaults.	런처와 화면 설정을 기본값으로 되돌립니다.
Diagnostics	진단
Detailed logging	자세한 로그
Keeps logs for normal sessions. Crash diagnostics are always preserved.	일반 실행의 로그도 남깁니다. 충돌 진단 정보는 항상 보관합니다.
Logs folder	로그 폴더
Open the folder containing session and crash logs	실행 로그와 충돌 로그가 있는 폴더를 엽니다
Open logs folder	로그 폴더 열기
Selected package	선택한 패키지
Copying the selected folder into the app...	선택한 폴더를 앱 안으로 복사하는 중...
No file picker is available on this device.	이 기기에는 파일 선택기가 없습니다.
The selected package cannot be opened.	선택한 패키지를 열 수 없습니다.
The selected package can only be streamed by the app that offers it. Copy it to the device's storage and select it there.	선택한 패키지는 그것을 제공하는 앱만 스트리밍할 수 있습니다. 기기 저장 공간에 복사한 뒤 거기서 선택하세요.
The selected folder cannot be read.	선택한 폴더를 읽을 수 없습니다.
No game found: select an extracted PS4 game or update folder (eboot.bin and sce_sys/param.sfo).	게임을 찾지 못했습니다. 풀어 둔 PS4 게임이나 업데이트 폴더(eboot.bin과 sce_sys/param.sfo)를 고르세요.
Recovery tools	복구 도구
Import or check the game and export the diagnostic log outside this launcher, for when it cannot install or start the game.	런처가 게임을 설치하거나 시작하지 못할 때를 위해, 런처 밖에서 게임을 가져오거나 검사하고 진단 로그를 내보냅니다.
Open recovery tools	복구 도구 열기
Port version	포트 버전
Platform	플랫폼
Libraries	라이브러리
Not installed	설치 안 됨
Could not open the logs folder.	로그 폴더를 열지 못했습니다.
Arachnophobia Safe Mode:\s	거미 공포증 안전 모드:\s
On.	켬.
Off.	끔.
Controller prompts:\s	컨트롤러 버튼 표시:\s
Game files unchanged.	게임 파일은 바뀌지 않았습니다.
Could not change the game files. See the log.	게임 파일을 바꾸지 못했습니다. 로그를 보세요.
Enabling Arachnophobia Safe Mode...	거미 공포증 안전 모드 켜는 중...
Disabling Arachnophobia Safe Mode...	거미 공포증 안전 모드 끄는 중...
Switching to Xbox prompts...	Xbox 버튼 표시로 바꾸는 중...
Restoring PlayStation prompts...	PlayStation 버튼 표시로 되돌리는 중...
Restoring\s	되돌리는 중:\s
Patching\s	패치하는 중:\s
Preparing the game...	게임 준비 중...
Verifying the installation...	설치 확인 중...
Finishing...	마무리하는 중...
Unpacking the game files...	게임 파일 푸는 중...
Checking the game files...	게임 파일 확인 중...
Unpacking the update...	업데이트 푸는 중...
Copying the game files...	게임 파일 복사 중...
Checking the package...	패키지 확인 중...
Checking the game folder...	게임 폴더 확인 중...
Cancelled	취소됨
Could not change the game files	게임 파일을 바꾸지 못했습니다
Game installed	게임 설치 완료
Dragon's Crown Pro is ready to play.	Dragon's Crown Pro를 플레이할 준비가 되었습니다.
Installation cancelled	설치 취소됨
The installed game was not changed.	설치된 게임은 바뀌지 않았습니다.
Not a PS4 package	PS4 패키지가 아닙니다
Select the Dragon's Crown Pro .pkg file.	Dragon's Crown Pro .pkg 파일을 고르세요.
This package cannot be unpacked	이 패키지는 풀 수 없습니다
It is encrypted for a PS4 console. Select a decrypted (fake) PKG of the game.	PS4 본체용으로 암호화되어 있습니다. 복호화된(fake) 게임 PKG를 고르세요.
Not a game folder	게임 폴더가 아닙니다
Select the folder that contains eboot.bin, sce_module and sce_sys.	eboot.bin, sce_module, sce_sys가 있는 폴더를 고르세요.
Wrong game	다른 게임입니다
This is not Dragon's Crown Pro.	Dragon's Crown Pro가 아닙니다.
This port supports\s	이 포트가 지원하는 버전:\s
 and\s	 및\s
The package or folder is incomplete or some of the game's files are missing. Copy or download it again.	패키지나 폴더가 불완전하거나 게임 파일 일부가 없습니다. 다시 복사하거나 내려받으세요.
The package or folder could not be read or is damaged. Check it, then try again.	패키지나 폴더를 읽을 수 없거나 손상되었습니다. 확인한 뒤 다시 해 보세요.
Choose another source	다른 원본을 고르세요
Select your game package or extracted game folder, not something inside the port's own game folder.	포트 자체 게임 폴더 안의 것이 아니라, 게임 패키지나 풀어 둔 게임 폴더를 고르세요.
Could not install the game	게임을 설치하지 못했습니다
The port's game folder holds other files. Move them out and try again.	포트의 게임 폴더에 다른 파일이 있습니다. 밖으로 옮긴 뒤 다시 해 보세요.
Not enough free space	여유 공간이 부족합니다
The game needs about 6 GB. Free up disk space and try again.	게임에는 약 6GB가 필요합니다. 저장 공간을 비운 뒤 다시 해 보세요.
The game files could not be written next to the port.	포트 옆에 게임 파일을 쓰지 못했습니다.
Could not prepare the game	게임을 준비하지 못했습니다
The game's code could not be prepared. The log has the details.	게임 코드를 준비하지 못했습니다. 자세한 내용은 로그에 있습니다.
Base game required	기본 게임이 필요합니다
This package is an update. Install the 1.00 base package of the same game first (CUSA10454 1.00 USA, CUSA07001 1.00 Japan or CUSA10209 1.00 Asia/Hong Kong), then install the update.	이 패키지는 업데이트입니다. 같은 게임의 1.00 기본 패키지(CUSA10454 1.00 북미, CUSA07001 1.00 일본, CUSA10209 1.00 아시아/홍콩)를 먼저 설치한 뒤 업데이트를 설치하세요.
Game activated	게임 활성화됨
The selected build is now the active game.	선택한 버전이 이제 사용 중인 게임입니다.
Already up to date	이미 최신입니다
This version is already the active game.	이 버전은 이미 사용 중인 게임입니다.
Dragon's Crown Pro version not supported yet	아직 지원하지 않는 Dragon's Crown Pro 버전
Diagnostic information was written to the latest log. Please share the latest log when reporting this version on GitHub.	진단 정보를 최신 로그에 기록했습니다. GitHub에 이 버전을 알릴 때 최신 로그를 함께 올려 주세요.
was recognized, but this executable variant is not supported yet.	버전은 인식했지만, 이 실행 파일 종류는 아직 지원하지 않습니다.
An unexpected error occurred.	예상하지 못한 오류가 발생했습니다.
Online play	온라인 플레이
Lets the game's own Online menu create and join rooms. Players meet in the lobby; the game itself runs directly between your PCs. With Leaderboard Participation on, your Online name and eligible results can appear in the public Leaderboards.	게임 자체 온라인 메뉴로 방을 만들고 참가할 수 있게 합니다. 플레이어는 로비에서 만나고, 게임 자체는 서로의 기기끼리 직접 돌아갑니다. 리더보드 참가를 켜면 온라인 이름과 해당 기록이 공개 리더보드에 나올 수 있습니다.
Online name	온라인 이름
What other players see: up to 16 letters, digits, - or _.	다른 플레이어에게 보이는 이름: 영문자, 숫자, - 또는 _로 최대 16자.
Your friend code	내 친구 코드
Share this code so another player can add you.	다른 플레이어가 나를 추가할 수 있게 이 코드를 알려 주세요.
Connection test	연결 테스트
Checks that you can reach the online service and that other players can reach you. Takes a few seconds.	온라인 서비스에 접속할 수 있는지, 다른 플레이어가 나에게 접속할 수 있는지 확인합니다. 몇 초 걸립니다.
Ping display	핑 표시
Shows the round trip to the other players in game. F3 switches it while playing.	게임 안에서 다른 플레이어와의 왕복 시간을 표시합니다. 플레이 중 F3으로 전환합니다.
Early Story Online	초반 스토리 온라인
Lets you host online play right after the tutorial. The tutorial remains single-player. Only the host needs this option; guests keep their own campaign progress. Early story rooms are friend/direct only.	튜토리얼 직후부터 온라인 방을 열 수 있게 합니다. 튜토리얼은 혼자 플레이합니다. 이 옵션은 호스트만 켜면 되고, 게스트는 자기 진행도를 유지합니다. 초반 스토리 방은 친구·직접 참가 전용입니다.
Cannot reach the online service right now. Run the Connection test for details.	지금은 온라인 서비스에 접속할 수 없습니다. 자세한 내용은 연결 테스트를 해 보세요.
Incompatible	호환 안 됨
New friend request	새 친구 요청
     Accept	     수락
Decline	거절
Not available right now	지금은 쓸 수 없음
Connecting...	연결 중...
Copy	복사
Friend code copied.	친구 코드를 복사했습니다.
Testing...	테스트 중...
Run test	테스트 실행
Friends	친구
Add a friend	친구 추가
Their friend code, for example ABCD-EFGH.	상대의 친구 코드입니다. 예: ABCD-EFGH.
Send request	요청 보내기
Your request is waiting for an answer.	요청이 답을 기다리는 중입니다.
Cancel request	요청 취소
Remove	삭제
Settings	설정
Lobby	로비
Show me in Lobby	로비에 나 보이기
Players in Lobby	로비에 있는 플레이어
Send friend request	친구 요청 보내기
Pending	대기 중
Accept	수락
No players are currently visible in the Lobby.	지금 로비에 보이는 플레이어가 없습니다.
%s more players are not shown.	플레이어 %s명은 표시하지 않았습니다.
The Lobby is not available right now.	지금은 로비를 쓸 수 없습니다.
Refresh lobby	로비 새로 고침
Refreshing...	새로 고치는 중...
Updated just now	방금 업데이트됨
Updated %s min ago	%s분 전 업데이트됨
Version unknown	버전 모름
Unrecognized version	알 수 없는 버전
Unknown platform	알 수 없는 플랫폼
Could not refresh the Lobby.	로비를 새로 고치지 못했습니다.
That player is no longer in the Lobby.	그 플레이어는 더 이상 로비에 없습니다.
No friends yet. A friend in a room appears in the game's Join Friends Room list.	아직 친구가 없습니다. 방에 있는 친구는 게임의 친구 방 참가 목록에 나옵니다.
Online, in a room	접속 중, 방에 있음
Offline	오프라인
 wants to be your friend	 님이 친구가 되고 싶어 합니다
If Windows asks whether to allow network access, choose Allow access so other players can connect to you.	Windows가 네트워크 접근을 허용할지 물으면, 다른 플레이어가 접속할 수 있게 액세스 허용을 고르세요.
Online service	온라인 서비스
Your online identity could not be created.	온라인 신원을 만들지 못했습니다.
Cannot reach the online service. Check your internet connection.	온라인 서비스에 접속할 수 없습니다. 인터넷 연결을 확인하세요.
Connected.	연결됨.
Not checked.	확인 안 됨.
Your router may stop some players from connecting to you.	공유기 때문에 일부 플레이어가 나에게 접속하지 못할 수 있습니다.
Direct connections	직접 연결
Another router is in front of yours (often your provider's), so it cannot be opened automatically.	내 공유기 앞에 다른 공유기(대개 통신사 장비)가 있어 자동으로 열 수 없습니다.
Automatic setup is not available on your router.	이 공유기에서는 자동 설정을 쓸 수 없습니다.
Router configuration	공유기 설정
Relay fallback	릴레이 대체 연결
Available. A match that cannot connect directly connects through the online service	쓸 수 있음. 직접 연결이 안 되는 방은 온라인 서비스를 거쳐 연결합니다
Not ready: cannot reach the online service	준비 안 됨: 온라인 서비스에 접속할 수 없음
Ready for online play	온라인 플레이 준비 완료
Ready for online play through the relay	릴레이를 통한 온라인 플레이 준비 완료
Ready for online play; direct depends on your network	온라인 플레이 준비 완료. 직접 연결은 네트워크에 따라 다름
Unlikely: your game and the online service use different public addresses (proxy or VPN?), and it cannot share the game's yet	어려움: 게임과 온라인 서비스의 공인 주소가 다르고(프록시나 VPN?), 아직 게임 주소를 공유할 수 없음
Your game and the online service use different public addresses (proxy or VPN?). Direct connectivity will be verified when joining a match	게임과 온라인 서비스의 공인 주소가 다릅니다(프록시나 VPN?). 직접 연결은 방에 참가할 때 확인합니다
Limited: the multiplayer UDP port could not be opened	제한됨: 멀티플레이 UDP 포트를 열지 못함
Limited: direct connections may be blocked by your network	제한됨: 네트워크가 직접 연결을 막을 수 있음
Limited: some players may not be able to connect to you	제한됨: 일부 플레이어가 나에게 접속하지 못할 수 있음
Install a supported game to view its trophies.	트로피를 보려면 지원되는 게임을 설치하세요.
Trophy metadata requires a Trophy Key.	트로피 정보에는 트로피 키가 필요합니다.
Dragon's Crown Pro PC does not include or generate this key.	Dragon's Crown Pro PC는 이 키를 포함하거나 만들지 않습니다.
You can enter your own key or import it from an existing shadPS4 installation.	직접 가진 키를 입력하거나, 설치된 shadPS4에서 가져올 수 있습니다.
The Trophy Key could not decrypt this game's trophy metadata.	트로피 키로 이 게임의 트로피 정보를 풀지 못했습니다.
Change the key, import another one, or remove it.	키를 바꾸거나, 다른 키를 가져오거나, 지우세요.
Trophy list unavailable	트로피 목록을 쓸 수 없음
This game folder has no trophy pack. Install the game again.	이 게임 폴더에는 트로피 묶음이 없습니다. 게임을 다시 설치하세요.
The game's trophy pack could not be read. Install the game again.	게임의 트로피 묶음을 읽지 못했습니다. 게임을 다시 설치하세요.
Enter Trophy Key	트로피 키 입력
Import from shadPS4...	shadPS4에서 가져오기...
Trophy Key	트로피 키
Configured	설정됨
Change...	바꾸기...
No file chooser (zenity or kdialog) is installed, so a key file cannot be imported here. Use Enter Trophy Key instead.	파일 선택기(zenity 또는 kdialog)가 설치되어 있지 않아 여기서 키 파일을 가져올 수 없습니다. 트로피 키 입력을 쓰세요.
Select a shadPS4 keys.json or config.toml	shadPS4 keys.json 또는 config.toml을 고르세요
shadPS4 key files	shadPS4 키 파일
No valid Trophy Key was found in this file.	이 파일에서 올바른 트로피 키를 찾지 못했습니다.
The Trophy Key could not be saved. Check that the user folder can be written.	트로피 키를 저장하지 못했습니다. 사용자 폴더에 쓸 수 있는지 확인하세요.
A Trophy Key is already configured. Replace it?	트로피 키가 이미 설정되어 있습니다. 바꿀까요?
Remove the Trophy Key? Your trophies are kept.	트로피 키를 지울까요? 트로피는 유지됩니다.
Show key	키 보기
Enter exactly 32 hexadecimal characters (0-9, A-F).	16진수 32자(0-9, A-F)를 정확히 입력하세요.
Replace	바꾸기
The Trophy Key could not be removed. Check that the user folder can be written.	트로피 키를 지우지 못했습니다. 사용자 폴더에 쓸 수 있는지 확인하세요.
%d / %d unlocked     %d%%	%d / %d 획득     %d%%
Saved trophies	저장된 트로피
Names, icons and grades appear once the trophy list can be read.	트로피 목록을 읽을 수 있으면 이름, 아이콘, 등급이 보입니다.
Trophy	트로피
%d / %d unlocked	%d / %d 획득
%d / %d unlocked     %d / %d G	%d / %d 획득     %d / %d G
UNLOCKED	획득
Unknown	알 수 없음
Select your Dragon's Crown Pro package (.pkg)	Dragon's Crown Pro 패키지(.pkg)를 고르세요
Up	위로
Show all files	모든 파일 보기
This folder cannot be read.	이 폴더를 읽을 수 없습니다.
This folder is empty.	이 폴더는 비어 있습니다.
No .pkg files or folders here.	여기에는 .pkg 파일이나 폴더가 없습니다.
../  (parent folder)	../  (상위 폴더)
Choose the .pkg file. Controller: D-pad to move, A to choose, B to cancel.	.pkg 파일을 고르세요. 컨트롤러: 방향키로 이동, A로 선택, B로 취소.
Select this folder	이 폴더 선택
Open the folder with eboot.bin, sce_module and sce_sys, then select it. Controller: D-pad to move, A to open, B to cancel.	eboot.bin, sce_module, sce_sys가 있는 폴더를 연 뒤 선택하세요. 컨트롤러: 방향키로 이동, A로 열기, B로 취소.
Program folder	프로그램 폴더
Home folder	홈 폴더
Downloads	다운로드
Desktop	바탕 화면
Documents	문서
Computer	컴퓨터
The game could not start	게임을 시작하지 못했습니다
Dragon's Crown Pro PC cannot run on this system.	Dragon's Crown Pro PC는 이 시스템에서 실행할 수 없습니다.
Checking for updates	업데이트 확인 중
Update available	업데이트 있음
Downloading update	업데이트 내려받는 중
Verifying update	업데이트 검증 중
Update ready	업데이트 준비 완료
Update check failed	업데이트 확인 실패
Update failed	업데이트 실패
Release notes	릴리스 노트
Contacting GitHub...	GitHub에 연결 중...
Version\s	버전\s
 is available	 이(가) 나왔습니다
You are using\s	지금 쓰는 버전:\s
UPDATE NOW	지금 업데이트
Automatic installation is not available.	자동 설치를 쓸 수 없습니다.
Downloading update\s	업데이트 내려받는 중\s
Checking the download and preparing the files.	내려받은 파일을 확인하고 파일을 준비하는 중입니다.
 is ready. The launcher will restart.	 준비 완료. 런처가 다시 시작됩니다.
RESTART TO UPDATE	다시 시작해서 업데이트
Check your connection and try again.	연결을 확인하고 다시 해 보세요.
RETRY	다시 시도
Checking for updates...	업데이트 확인 중...
Downloading update...	업데이트 내려받는 중...
This build's version could not be read.	이 빌드의 버전을 읽지 못했습니다.
The update check could not start.	업데이트 확인을 시작하지 못했습니다.
The update check failed.	업데이트 확인에 실패했습니다.
The update response could not be read.	업데이트 응답을 읽지 못했습니다.
The update address is not secure.	업데이트 주소가 안전하지 않습니다.
The update package address is not secure.	업데이트 패키지 주소가 안전하지 않습니다.
The update package has an invalid size.	업데이트 패키지 크기가 올바르지 않습니다.
The checksum address is not secure.	체크섬 주소가 안전하지 않습니다.
The published checksum file does not match its own digest.	게시된 체크섬 파일이 자체 다이제스트와 맞지 않습니다.
The published checksum file is not valid.	게시된 체크섬 파일이 올바르지 않습니다.
The release does not provide a trusted SHA-256 checksum.	이 릴리스에는 믿을 수 있는 SHA-256 체크섬이 없습니다.
The update download is incomplete.	업데이트를 끝까지 내려받지 못했습니다.
The downloaded update does not match its SHA-256 checksum.	내려받은 업데이트가 SHA-256 체크섬과 맞지 않습니다.
Cannot write the update manifest.	업데이트 목록 파일을 쓸 수 없습니다.
The update download could not start.	업데이트 내려받기를 시작하지 못했습니다.
The update download failed.	업데이트 내려받기에 실패했습니다.
The update helper is missing from this installation.	이 설치에는 업데이트 도우미가 없습니다.
The update helper is missing from this installation. Reinstall this release to enable automatic updates.	이 설치에는 업데이트 도우미가 없습니다. 자동 업데이트를 쓰려면 이 릴리스를 다시 설치하세요.
Automatic installation is available in the AppImage build.	자동 설치는 AppImage 빌드에서 쓸 수 있습니다.
On Android, install the new release's APK; the app does not replace itself.	안드로이드에서는 새 릴리스의 APK를 설치하세요. 앱이 스스로 바뀌지 않습니다.
The updater has no package name for this build.	이 빌드에는 업데이트용 패키지 이름이 없습니다.
The release response is too large.	릴리스 응답이 너무 큽니다.
The game process was already created.	게임 프로세스가 이미 만들어졌습니다.
The game runs in the launcher's process on this system.	이 시스템에서는 게임이 런처 프로세스 안에서 돌아갑니다.
The update helper is only used on Windows.	업데이트 도우미는 Windows에서만 씁니다.
Cannot find a temporary folder for the update.	업데이트용 임시 폴더를 찾지 못했습니다.
Cannot find a free temporary folder for the update.	업데이트용 빈 임시 폴더를 찾지 못했습니다.
The update workspace cannot be inside the installation.	업데이트 작업 폴더는 설치 폴더 안에 둘 수 없습니다.
Cannot create the update workspace.	업데이트 작업 폴더를 만들 수 없습니다.
Automatic installation is not available in this build.	이 빌드에서는 자동 설치를 쓸 수 없습니다.
The update test checksum is not valid.	업데이트 테스트 체크섬이 올바르지 않습니다.
Off disables controller vibration. Applies at the next game start.	끄면 컨트롤러 진동을 쓰지 않습니다. 다음에 게임을 시작할 때 적용됩니다.
Nintendo Controls	닌텐도식 조작
Swaps Cross with Circle and Square with Triangle on every controller. Menu buttons and button pictures are separate settings.	모든 컨트롤러에서 ×와 ○, □와 △를 맞바꿉니다. 메뉴 버튼과 버튼 그림은 따로 설정합니다.
Swaps Cross with Circle and Square with Triangle on every controller. Japanese Menu Buttons and Controller prompts are separate settings. Applies at the next game start.	모든 컨트롤러에서 ×와 ○, □와 △를 맞바꿉니다. 일본식 메뉴 버튼과 컨트롤러 버튼 표시는 따로 설정합니다. 다음에 게임을 시작할 때 적용됩니다.
Skip startup logos and the opening movie and go straight to the title screen	시작 로고와 오프닝 영상을 건너뛰고 바로 타이틀 화면으로 갑니다
Unlocks all Gallery content while enabled without changing save progress	켜 두는 동안 세이브 진행도는 그대로 두고 갤러리를 전부 엽니다
Share Boss Battle Statistics	보스 배틀 통계 공유
Share Device Diagnostics	기기 진단 정보 공유
Sends one anonymous report after each game run: Android version, device and SoC model, GPU, graphics driver, RAM size group, display, render resolution, game and app version, frame rate and frame times, memory use, and how the run ended (normal exit, crash, freeze). No account, name, save, log, serial number or other device identifier is sent. Off discards reports not sent yet. Bug reports are separate and always ask first.	게임을 마칠 때마다 익명 보고서 하나를 보냅니다: 안드로이드 버전, 기기와 SoC 모델, GPU, 그래픽 드라이버, RAM 크기 구간, 화면, 렌더 해상도, 게임과 앱 버전, 프레임 수와 프레임 시간, 메모리 사용량, 실행이 끝난 방식(정상 종료, 충돌, 멈춤). 계정, 이름, 세이브, 로그, 일련번호 같은 기기 식별 정보는 보내지 않습니다. 끄면 아직 보내지 않은 보고서는 버립니다. 버그 보고는 따로이며 항상 먼저 묻습니다.
Sends your Boss Battle results (boss, class, level, difficulty, outcome, fight time and integrity) to the community server, also without Online Play. No save, inventory or name is sent, and these statistics are never shown in public rankings: the Leaderboards come from Online Play. Off discards results not sent yet. Applies at the next game start.	보스 배틀 결과(보스, 직업, 레벨, 난이도, 결과, 전투 시간, 무결성)를 커뮤니티 서버로 보냅니다. 온라인 플레이를 안 해도 보냅니다. 세이브, 인벤토리, 이름은 보내지 않으며, 이 통계는 공개 순위에 나오지 않습니다. 리더보드는 온라인 플레이에서 나옵니다. 끄면 아직 보내지 않은 결과는 버립니다. 다음에 게임을 시작할 때 적용됩니다.
Not available for this build yet: its executable has not been checked.	이 버전에서는 아직 쓸 수 없습니다: 실행 파일을 아직 검증하지 않았습니다.
Adds Boss Battle to the Dragon's Haven Inn menu, after Report adventurers. Fights there never change campaign progress. Online, only the host needs this option; guests with a compatible version join automatically.	드래곤스 헤이븐 여관 메뉴의 모험가 보고 다음에 보스 배틀을 추가합니다. 거기서 하는 전투는 캠페인 진행에 영향을 주지 않습니다. 온라인에서는 호스트만 이 옵션을 켜면 되고, 호환되는 버전의 게스트는 자동으로 참가합니다.
Adds Boss Battle to the Dragon's Haven Inn menu, after Report adventurers. Applies the next time the Inn menu opens. Fights there never change campaign progress. Online, only the host needs this option; guests with a compatible version join automatically.	드래곤스 헤이븐 여관 메뉴의 모험가 보고 다음에 보스 배틀을 추가합니다. 다음에 여관 메뉴를 열 때 적용됩니다. 거기서 하는 전투는 캠페인 진행에 영향을 주지 않습니다. 온라인에서는 호스트만 이 옵션을 켜면 되고, 호환되는 버전의 게스트는 자동으로 참가합니다.
Boss Battle	보스 배틀
Character Highlight	캐릭터 강조
View / Back + R3	View / Back + R3
View / Back + L3	View / Back + L3
L1 + R3	L1 + R3
R1 + L3	R1 + L3
Highlights your locally controlled character on this screen only: the chord on a controller outlines the player it drives, and again turns it off. Never shared online; every session starts with it off.	이 화면에서만 내가 조작하는 캐릭터를 강조합니다. 컨트롤러에서 이 조합을 누르면 그 컨트롤러가 움직이는 플레이어에 윤곽선이 생기고, 한 번 더 누르면 꺼집니다. 온라인에 공유되지 않으며, 실행할 때마다 꺼진 상태로 시작합니다.
Not available for this build yet: its cooking camp has not been checked.	이 버전에서는 아직 쓸 수 없습니다: 요리 캠프를 아직 검증하지 않았습니다.
Return to tavern	여관으로 돌아가기
Attempts	도전 횟수
Return to Dragon's Haven Inn.	드래곤스 헤이븐 여관으로 돌아갑니다.
Fight this boss with the party prepared in the Inn. Campaign progress does not change.	여관에서 꾸린 파티로 이 보스와 싸웁니다. 캠페인 진행은 바뀌지 않습니다.
Pending: not yet confirmed in game. The fight, the victory and the return to the Inn still need a full run.	확인 대기: 아직 게임에서 확인하지 않았습니다. 전투, 승리, 여관 복귀를 끝까지 해 봐야 합니다.
This boss cannot be started now.	지금은 이 보스를 시작할 수 없습니다.
Boss Battle is not available for this game build.	이 게임 버전에서는 보스 배틀을 쓸 수 없습니다.
Fight All stopped: a safety check failed. The character progression saved so far is kept.	연속 전투 중지: 안전 검사에 실패했습니다. 지금까지 저장된 캐릭터 성장은 유지됩니다.
Online Boss Battle is not available yet.	온라인 보스 배틀은 아직 쓸 수 없습니다.
Boss Battle did not start: the campaign save could not be protected. Try again.	보스 배틀을 시작하지 않았습니다: 캠페인 세이브를 보호하지 못했습니다. 다시 해 보세요.
Boss Battle did not start: the campaign state could not be kept.	보스 배틀을 시작하지 않았습니다: 캠페인 상태를 유지하지 못했습니다.
Boss Battle: the game did not start the battle.	보스 배틀: 게임이 전투를 시작하지 않았습니다.
Boss Battle: the game did not enter the boss arena.	보스 배틀: 게임이 보스 경기장에 들어가지 않았습니다.
Boss Battle could not put the campaign back. Saving keeps your progress from before the fight; restart the game before playing on.	보스 배틀이 캠페인을 되돌려 놓지 못했습니다. 저장하면 전투 전 진행도가 유지됩니다. 계속하기 전에 게임을 다시 시작하세요.
Off: %s confirms and %s cancels in menus. On: %s confirms and %s cancels, as in the Japanese release. Combat controls do not change. Applies at the next game start.	끔: 메뉴에서 %s가 확인, %s가 취소입니다. 켬: 일본판처럼 %s가 확인, %s가 취소입니다. 전투 조작은 바뀌지 않습니다. 다음에 게임을 시작할 때 적용됩니다.
Cross	×
Circle	○
Square	□
Triangle	△
Auto picks the best renderer and Vulkan version. Vulkan 1.3 is the standard renderer; Vulkan 1.2 and 1.1 are experimental modes for older cards and drivers, can be slower and need specific hardware features. OpenGL and Direct3D 11 are experimental and render only part of the game.	자동은 가장 좋은 렌더러와 Vulkan 버전을 고릅니다. Vulkan 1.3이 기본 렌더러이고, Vulkan 1.2와 1.1은 오래된 카드와 드라이버용 실험 모드로 더 느릴 수 있고 특정 하드웨어 기능이 필요합니다. OpenGL과 Direct3D 11은 실험적이며 게임의 일부만 그립니다.
Game files missing	게임 파일 없음
Windows could not start it (error %s).	Windows가 시작하지 못했습니다(오류 %s).
No player has that friend code.	그 친구 코드를 가진 플레이어가 없습니다.
That is not a valid friend code.	올바른 친구 코드가 아닙니다.
Too many friends or pending requests.	친구나 대기 중인 요청이 너무 많습니다.
The online service did not answer. Try again.	온라인 서비스가 응답하지 않았습니다. 다시 해 보세요.
The online service refused the request (%s).	온라인 서비스가 요청을 거절했습니다(%s).
Request sent to %s.	%s 님에게 요청을 보냈습니다.
%s is now your friend.	%s 님과 친구가 되었습니다.
Connected · %s ms	연결됨 · %s ms
UDP endpoint available. Direct peer connectivity will be verified when joining a match	UDP 엔드포인트 사용 가능. 직접 연결은 방에 참가할 때 확인합니다
UDP endpoint available on UDP port %s. Direct peer connectivity will be verified when joining a match	UDP 포트 %s에서 UDP 엔드포인트 사용 가능. 직접 연결은 방에 참가할 때 확인합니다
UDP endpoint probably available. Direct peer connectivity will be verified when joining a match	UDP 엔드포인트를 쓸 수 있을 것 같습니다. 직접 연결은 방에 참가할 때 확인합니다
UDP endpoint probably available on UDP port %s. Direct peer connectivity will be verified when joining a match	UDP 포트 %s에서 UDP 엔드포인트를 쓸 수 있을 것 같습니다. 직접 연결은 방에 참가할 때 확인합니다
UDP endpoint available through your router. Direct peer connectivity will be verified when joining a match	공유기를 통해 UDP 엔드포인트 사용 가능. 직접 연결은 방에 참가할 때 확인합니다
UDP endpoint available through your router on UDP port %s. Direct peer connectivity will be verified when joining a match	공유기를 통해 UDP 포트 %s에서 UDP 엔드포인트 사용 가능. 직접 연결은 방에 참가할 때 확인합니다
May be blocked by your network or firewall.	네트워크나 방화벽이 막고 있을 수 있습니다.
May be blocked by your network or firewall on UDP port %s.	UDP 포트 %s를 네트워크나 방화벽이 막고 있을 수 있습니다.
Your router may stop some players from connecting to you on UDP port %s.	공유기 때문에 일부 플레이어가 UDP 포트 %s로 나에게 접속하지 못할 수 있습니다.
Cannot open UDP port %s. Another program may already be using it, or network security may be blocking it.	UDP 포트 %s를 열 수 없습니다. 다른 프로그램이 쓰고 있거나 네트워크 보안이 막고 있을 수 있습니다.
Could not start the download.	내려받기를 시작하지 못했습니다.
Could not reach the server. Check your internet connection and try again.	서버에 접속하지 못했습니다. 인터넷 연결을 확인하고 다시 해 보세요.
The server answered %s.	서버 응답: %s.
Cancelled.	취소됨.
The server took too long to answer.	서버 응답이 너무 늦습니다.
The server sent more data than expected.	서버가 예상보다 많은 데이터를 보냈습니다.
The download was interrupted.	내려받기가 중단되었습니다.
The download failed. Check your internet connection and try again.	내려받기에 실패했습니다. 인터넷 연결을 확인하고 다시 해 보세요.
Cannot write %s.	%s 파일을 쓸 수 없습니다.
Cannot read the downloaded update.	내려받은 업데이트를 읽을 수 없습니다.
The downloaded update is not a valid ZIP archive.	내려받은 업데이트가 올바른 ZIP 압축 파일이 아닙니다.
The downloaded update is too large.	내려받은 업데이트가 너무 큽니다.
The update archive is damaged.	업데이트 압축 파일이 손상되었습니다.
The update archive is empty.	업데이트 압축 파일이 비어 있습니다.
The update archive is too large when unpacked.	업데이트 압축 파일을 풀면 너무 큽니다.
The update archive holds too many files.	업데이트 압축 파일에 파일이 너무 많습니다.
Cannot create the update staging folder.	업데이트 준비 폴더를 만들 수 없습니다.
Cannot read the update staging folder.	업데이트 준비 폴더를 읽을 수 없습니다.
Cannot write the update file %s.	업데이트 파일 %s를 쓸 수 없습니다.
Cannot write the update job.	업데이트 작업 파일을 쓸 수 없습니다.
Could not prepare the program environment.	프로그램 환경을 준비하지 못했습니다.
Could not start the program (%s).	프로그램을 시작하지 못했습니다(%s).
Automatic updates are only available in the Linux AppImage build.	자동 업데이트는 리눅스 AppImage 빌드에서만 쓸 수 있습니다.
Cannot back up the installed AppImage.	설치된 AppImage를 백업할 수 없습니다.
Cannot read the installed AppImage.	설치된 AppImage를 읽을 수 없습니다.
Cannot replace the installed AppImage.	설치된 AppImage를 바꿀 수 없습니다.
Cannot write the updated AppImage next to the installed one.	설치된 AppImage 옆에 업데이트된 AppImage를 쓸 수 없습니다.
Cannot make the updated AppImage executable.	업데이트된 AppImage를 실행 가능하게 만들 수 없습니다.
The updated AppImage could not be verified.	업데이트된 AppImage를 검증하지 못했습니다.
The downloaded AppImage or the installed AppImage is missing.	내려받은 AppImage나 설치된 AppImage가 없습니다.
Hidden Trophy	숨겨진 트로피
Unlock this trophy to see what it is.	이 트로피를 얻으면 무엇인지 볼 수 있습니다.
All files	모든 파일
Bug Report	버그 보고
Report a problem and send it with one game log.	문제를 알리고 게임 로그 하나와 함께 보냅니다.
No personal user data is intentionally included.	개인 사용자 정보는 일부러 넣지 않습니다.
Before anything is sent, the launcher takes addresses, user and computer names, private folders, passwords, online secrets and other players' details out of the selected log. Automatic filtering cannot promise to catch everything, so open the preview if you want to check what goes out.	보내기 전에 런처가 선택한 로그에서 주소, 사용자·컴퓨터 이름, 개인 폴더, 비밀번호, 온라인 비밀 정보, 다른 플레이어 정보를 빼냅니다. 자동 필터가 전부 걸러 낸다고 장담할 수는 없으니, 무엇이 나가는지 확인하려면 미리 보기를 여세요.
1. Report the problem	1. 문제 알리기
2. Choose one game log	2. 게임 로그 하나 고르기
3. Preview what will be sent	3. 보낼 내용 미리 보기
4. Send	4. 보내기
What were you doing, what went wrong, and does it happen every time?	무엇을 하던 중이었고, 무엇이 잘못됐고, 매번 그런가요?
No game log is available yet, so a report cannot be sent. Start the game once and try again. With Detailed logging off on the About page, only sessions that crashed keep a log.	아직 게임 로그가 없어서 보고를 보낼 수 없습니다. 게임을 한 번 시작한 뒤 다시 해 보세요. 정보 페이지에서 자세한 로그가 꺼져 있으면 충돌한 실행만 로그가 남습니다.
The newest logs of the game, most recent first. Only the one you choose is sent.	가장 최근 게임 로그부터 보입니다. 고른 로그 하나만 보냅니다.
Send this log	이 로그 보내기
Selected log	선택한 로그
Last written	마지막 기록
Size	크기
View selected log	선택한 로그 보기
Preview	미리 보기
Shows exactly what will be sent, after the privacy filter.	개인 정보 필터를 거친 뒤 실제로 보낼 내용을 그대로 보여 줍니다.
Please describe the problem, minimum 10 characters	문제를 설명해 주세요. 최소 10자
There is no game log to send.	보낼 게임 로그가 없습니다.
Current launcher session	지금 런처 실행
Current session · Launcher + gameplay	지금 실행 · 런처 + 게임플레이
My reports	내 보고
Only reports sent from this PC are listed here.	이 기기에서 보낸 보고만 여기에 나옵니다.
No reports sent from this PC	이 기기에서 보낸 보고가 없습니다
New	새 보고
Investigating	조사 중
Awaiting player test	플레이어 테스트 대기
Did this fix the issue?	이 문제가 해결됐나요?
Yes, fixed	네, 해결됨
No, still happening	아니요, 아직 그래요
You confirmed that this issue is fixed	이 문제가 해결됐다고 확인했습니다
The issue is still happening	문제가 아직 일어납니다
Please send a new Bug Report so we can receive fresh logs	새 로그를 받을 수 있게 버그 보고를 새로 보내 주세요
Send a new report	새 보고 보내기
Could not reach the online service. Your answer was not sent.	온라인 서비스에 접속하지 못했습니다. 답을 보내지 못했습니다.
Your answer could not be sent. Try again later.	답을 보내지 못했습니다. 나중에 다시 해 보세요.
Fixed	해결됨
Cannot reproduce	재현 안 됨
Duplicate	중복
Not a bug	버그 아님
Closed	닫힘
Fixed in version	해결된 버전
Message from developer	개발자 메시지
Updated	업데이트됨
Refresh	새로 고침
Checking...	확인 중...
Could not check for updates. The last known status is shown.	업데이트를 확인하지 못했습니다. 마지막으로 알려진 상태를 보여 줍니다.
View details	자세히 보기
Close details	자세히 닫기
Report ID	보고 ID
Submitted	보낸 날짜
Status	상태
Status updated	상태 업데이트됨
What was sent	보낸 내용
Hide report	보고 숨기기
Loading...	불러오는 중...
This report is no longer available online.	이 보고는 더 이상 온라인에 없습니다.
Remove from this PC	이 기기에서 지우기
Removes it from this list only. The report stays with the developer.	이 목록에서만 지웁니다. 보고는 개발자에게 남아 있습니다.
Remove this report from this PC?	이 기기에서 이 보고를 지울까요?
A report has an update	보고에 업데이트가 있습니다
Its status changed since you last looked.	마지막으로 본 뒤 상태가 바뀌었습니다.
A report has a new reply	보고에 새 답장이 있습니다
The developer replied to one of your reports.	개발자가 내 보고 중 하나에 답장했습니다.
New reply	새 답장
No longer available	더 이상 없음
This report was removed from the online service. The last known status is shown.	이 보고는 온라인 서비스에서 지워졌습니다. 마지막으로 알려진 상태를 보여 줍니다.
The report was sent, but it could not be added to My reports on this PC.	보고는 보냈지만 이 기기의 내 보고 목록에 추가하지 못했습니다.
Last gameplay	마지막 게임플레이
Gameplay session	게임플레이 실행
Launcher only	런처만
Open preview	미리 보기 열기
Close preview	미리 보기 닫기
That log could not be read. Choose another one and try again.	그 로그를 읽지 못했습니다. 다른 로그를 고른 뒤 다시 해 보세요.
Send report	보고 보내기
Sends the selected log after the privacy filter is applied.	개인 정보 필터를 거친 뒤 선택한 로그를 보냅니다.
Sending...	보내는 중...
Sending your report...	보고를 보내는 중...
This takes a few seconds.	몇 초 걸립니다.
Report ID:	보고 ID:
Report sent successfully	보고를 보냈습니다
Copy report ID	보고 ID 복사
Report ID copied.	보고 ID를 복사했습니다.
Daily report limit reached	하루 보고 한도에 도달했습니다
Too many reports were sent recently	최근에 보고를 너무 많이 보냈습니다
Please try again later	나중에 다시 해 보세요
Cannot reach the online service	온라인 서비스에 접속할 수 없습니다
Check your connection and press Send report again; your text is kept.	연결을 확인하고 보고 보내기를 다시 누르세요. 쓴 내용은 남아 있습니다.
The report was not accepted	보고가 받아들여지지 않았습니다
Change the description or choose another log, then send it again.	설명을 바꾸거나 다른 로그를 고른 뒤 다시 보내세요.
The online service could not take the report	온라인 서비스가 보고를 받지 못했습니다
This is not your fault. Try again in a few minutes; your text is kept.	사용자 잘못이 아닙니다. 몇 분 뒤에 다시 해 보세요. 쓴 내용은 남아 있습니다.
Description	설명
Launcher version	런처 버전
Game build	게임 빌드
Game version	게임 버전
CUSA	CUSA
Operating system	운영 체제
Log shortened to its end	로그 끝부분만 남김
Log after privacy filtering	개인 정보 필터를 거친 로그
Editor	편집기
Save Data	세이브 데이터
Character	캐릭터
Appearance	외형
Progression	진행도
Equipment	장비
Apply Changes	변경 적용
Unsaved changes	적용 안 한 변경
You have unsaved changes. Apply them, discard them, or cancel.	적용하지 않은 변경이 있습니다. 적용하거나, 버리거나, 취소하세요.
Select save	세이브 선택
None	없음
Current	현재
Modified	수정됨
Characters	캐릭터
DATA slot	DATA 슬롯
The three DATA records inside SAVE0.DAT. Gold belongs to the DATA slot, not to a character.	SAVE0.DAT 안의 DATA 기록 세 개입니다. 골드는 캐릭터가 아니라 DATA 슬롯에 속합니다.
The gold of this DATA slot, up to 99,999,999.	이 DATA 슬롯의 골드입니다. 최대 99,999,999.
Import and Backup	가져오기와 백업
Select a Dragon's Crown save	Dragon's Crown 세이브를 고르세요
Save files	세이브 파일
Import rejected	가져오기 거부됨
unknown error	알 수 없는 오류
Import folder	폴더 가져오기
Import folder...	폴더 가져오기...
Select a savedata folder	savedata 폴더를 고르세요
Detected source	찾은 원본
Destination	대상
Confirm Import	가져오기 확인
Select a save first.	먼저 세이브를 고르세요.
Import failed	가져오기 실패
Save imported.	세이브를 가져왔습니다.
Create backup	백업 만들기
Copy this save into the backup folder, dated and never overwritten.	이 세이브를 백업 폴더에 날짜를 붙여 복사합니다. 덮어쓰지 않습니다.
Backup created.	백업을 만들었습니다.
Could not create the backup.	백업을 만들지 못했습니다.
Open backup folder	백업 폴더 열기
Backups are stored in the user folder, under save_backups.	백업은 사용자 폴더의 save_backups에 저장됩니다.
Restore	복원
No backups yet.	아직 백업이 없습니다.
Restore backup	백업 복원
Restores a dated backup over the selected save, backing up the current one first.	날짜가 붙은 백업을 선택한 세이브 위에 복원합니다. 지금 세이브를 먼저 백업합니다.
Choose a backup	백업을 고르세요
Restore failed	복원 실패
Backup restored.	백업을 복원했습니다.
Select a save and DATA slot first.	먼저 세이브와 DATA 슬롯을 고르세요.
Selecting a character never writes to the save.	캐릭터를 고르기만 해서는 세이브에 아무것도 쓰지 않습니다.
Select a character to edit it. Nothing is written until Apply Changes.	편집할 캐릭터를 고르세요. 변경 적용을 누르기 전에는 아무것도 쓰지 않습니다.
Back to Characters	캐릭터 목록으로
Lv	Lv
Choose a character	캐릭터를 고르세요
No character selected.	선택한 캐릭터가 없습니다.
Name	이름
Class	직업
Slot	슬롯
Character Editor	캐릭터 편집기
The character's name, up to 8 letters.	캐릭터 이름입니다. 최대 8글자.
Level	레벨
Skill Points	스킬 포인트
Skill points available to spend.	쓸 수 있는 스킬 포인트입니다.
Gold belongs to this save data	골드는 이 세이브 데이터에 속합니다
Stats	능력치
Current HP	현재 HP
Current hit points; at most the maximum.	현재 HP입니다. 최대치를 넘을 수 없습니다.
Maximum hit points.	최대 HP입니다.
STR (Strength)	STR (힘)
CON (Constitution)	CON (체력)
DEX (Dexterity)	DEX (민첩)
INT (Intelligence)	INT (지력)
MGR (Magic Resistance)	MGR (마법 저항)
LUC (Luck)	LUC (운)
Could not write the character stats; nothing was applied.	캐릭터 능력치를 쓰지 못했습니다. 아무것도 적용하지 않았습니다.
Difficulty	난이도
Difficulty belongs to this character and can be changed here	난이도는 이 캐릭터에 속하며 여기서 바꿀 수 있습니다
Normal	노멀
Hard	하드
Infernal	인퍼널
Ultimate	얼티밋
Select a character first.	먼저 캐릭터를 고르세요.
Owned by	소유자
Difficulty, story progress, the Labyrinth of Chaos and the Tower of Mirages are shown as they become proven. Gold is edited under Save; it belongs to the DATA slot.	난이도, 스토리 진행, 혼돈의 미궁, 환영의 탑은 검증되는 대로 보여 줍니다. 골드는 세이브에서 편집하며, DATA 슬롯에 속합니다.
Equipment and inventory are read-only in this version. Editing them safely needs the full item-record layout, which is not yet proven.	이 버전에서 장비와 인벤토리는 읽기 전용입니다. 안전하게 편집하려면 아이템 기록 구조 전체를 알아야 하는데, 아직 검증되지 않았습니다.
The changes are not valid and were not saved.	변경 내용이 올바르지 않아 저장하지 않았습니다.
Could not create a backup; the save was not changed.	백업을 만들지 못해 세이브를 바꾸지 않았습니다.
Could not write the save; the original was left untouched.	세이브를 쓰지 못했습니다. 원본은 그대로 두었습니다.
Changes applied.	변경을 적용했습니다.
Changes discarded.	변경을 버렸습니다.
Fighter	파이터
Amazon	아마존
Elf	엘프
Dwarf	드워프
Wizard	위저드
Sorceress	소서리스
Discard Changes	변경 버리기
The Editor has unapplied changes. Use Apply Changes or Discard Changes on the Editor page first.	편집기에 적용하지 않은 변경이 있습니다. 먼저 편집기 페이지에서 변경 적용이나 변경 버리기를 쓰세요.
Asset unavailable	자료를 쓸 수 없음
Reset Part	부위 초기화
Hiding it can show areas the game never paints.	숨기면 게임이 칠하지 않는 부분이 보일 수 있습니다.
Some saved looks could not be read; the others were kept. Apply Changes keeps a copy of the old file first.	저장된 외형 일부를 읽지 못했습니다. 나머지는 유지했습니다. 변경 적용은 옛 파일 사본을 먼저 남깁니다.
Saved looks could not be read. You can still edit; to save, keep a copy of the old file and start new looks.	저장된 외형을 읽지 못했습니다. 편집은 할 수 있으며, 저장하려면 옛 파일 사본을 남기고 새 외형을 시작하세요.
Keep a Copy and Start New	사본 남기고 새로 시작
A copy of the old looks was kept. Apply Changes saves the new ones.	옛 외형 사본을 남겼습니다. 변경 적용을 누르면 새 외형을 저장합니다.
Could not keep a copy of the old looks; nothing was changed.	옛 외형 사본을 남기지 못했습니다. 아무것도 바꾸지 않았습니다.
Saved looks could not be opened, so changes to them cannot be saved now.	저장된 외형을 열지 못해 지금은 변경을 저장할 수 없습니다.
Saved looks could not be read. Use Keep a Copy and Start New on the Appearance page, then Apply Changes.	저장된 외형을 읽지 못했습니다. 외형 페이지에서 사본 남기고 새로 시작을 쓴 뒤 변경 적용을 누르세요.
Saved looks could not be opened, so the changes were not saved.	저장된 외형을 열지 못해 변경을 저장하지 않았습니다.
This look keeps a costume from another launcher version. Edits here change the original outfit.	이 외형에는 다른 런처 버전의 의상이 남아 있습니다. 여기서 편집하면 원래 의상이 바뀝니다.
Armor	갑옷
Engraved Trim	문양 테두리
Crest	문장
Crest Accent	문장 강조색
Face	얼굴
Hood	두건
Hood Style	두건 모양
Hood Style is unavailable for this Wizard model.	이 위저드 모델에서는 두건 모양을 쓸 수 없습니다.
Original	원본
Horns	
Sword	검
Shield	방패
Shield Accent	방패 강조색
Accent	강조색
Axe	도끼
Bow	활
Hammers	해머
Staff	지팡이
Eyes	눈
Bust Lace	가슴 레이스
Sleeve Frills	소매 프릴
Random	무작위
All Colors Random	모든 색 무작위
Gives every part a new color; visibility and the base color stay.	모든 부위에 새 색을 줍니다. 보이기 설정과 기본 색은 유지됩니다.
Leather	가죽
Skin	피부
Boots & Gauntlets	부츠와 건틀릿
Bikini	비키니
Hood & Cape	두건과 망토
Tunic	튜닉
Collar	옷깃
Shorts	반바지
Laces & Trim	끈과 장식
Quiver	화살통
Arrows	화살
Boots	부츠
Accessories	장신구
Beard	수염
Cape	망토
Helmet	투구
Wrist Guards	손목 보호대
Belt	벨트
Dress	드레스
Hat	모자
Bodice	보디스
Eye	눈
Hat Band	모자 띠
Robe	로브
Trousers	바지
Pendant	펜던트
Gloves	장갑
Compatible with PS4, PS3 and PS Vita saves.	PS4, PS3, PS Vita 세이브와 호환됩니다.
Import a complete save folder.	세이브 폴더 전체를 가져옵니다.
Base Color	기본 색
Color	색
The native color the custom changes are drawn over.	사용자 변경이 위에 그려지는 원래 색입니다.
Selected Part	선택한 부위
Click the character, or choose a part here.	캐릭터를 클릭하거나 여기서 부위를 고르세요.
Recolors the part and keeps its painted shading.	음영은 그대로 두고 부위 색만 바꿉니다.
Visibility	보이기
Part Visibility	부위 보이기
Part Color	부위 색
Edit Appearance	외형 편집
Loading appearance...	외형 불러오는 중...
Loading Bug Report...	버그 보고 불러오는 중...
Crash detected	충돌 감지됨
Ended abnormally	비정상 종료
Attach crash report	충돌 보고서 첨부
Includes the crash dump to help diagnose the problem. A crash dump may contain process memory used for diagnostics, and it is not filtered like the log.	문제 진단을 돕기 위해 충돌 덤프를 함께 보냅니다. 충돌 덤프에는 진단에 쓰인 프로세스 메모리가 들어 있을 수 있으며, 로그처럼 필터를 거치지 않습니다.
The crash dump of this session cannot be sent, so only the log is.	이번 실행의 충돌 덤프는 보낼 수 없어서 로그만 보냅니다.
Crash report	충돌 보고서
sent as a file, not shown here	화면에 표시하지 않고 파일로 보냄
Uploading the crash report...	충돌 보고서 올리는 중...
This can take a little longer than the report itself.	보고서보다 조금 더 걸릴 수 있습니다.
The crash report was uploaded with it.	충돌 보고서도 함께 올렸습니다.
The report was sent, but its crash report could not be uploaded.	보고는 보냈지만 충돌 보고서를 올리지 못했습니다.
Retry crash report upload	충돌 보고서 다시 올리기
Loading Editor...	편집기 불러오는 중...
Loading Trophies...	트로피 불러오는 중...
Installed game	설치된 게임
save found	개의 세이브를 찾음
saves found	개의 세이브를 찾음
Install the game first to edit characters	캐릭터를 편집하려면 먼저 게임을 설치하세요
character	명의 캐릭터
characters	명의 캐릭터
No saves found for the installed game	설치된 게임의 세이브가 없습니다
This save could not be loaded.	이 세이브를 불러오지 못했습니다.
Unable to load appearance	외형을 불러올 수 없음
Still preparing the character art (%s)...	캐릭터 그림을 아직 준비하는 중입니다(%s)...
Back to Character Editor	캐릭터 편집기로
Reset Custom	사용자 변경 초기화
Removes every custom change and shows the base color again.	모든 사용자 변경을 지우고 기본 색을 다시 보여 줍니다.
Remove every custom change of this character?	이 캐릭터의 사용자 변경을 전부 지울까요?
Remove changes	변경 지우기
Keep changes	변경 유지
Could not write the custom appearance; nothing was applied.	사용자 외형을 쓰지 못했습니다. 아무것도 적용하지 않았습니다.
Hair	머리카락
Tattoo	문신
Feather	깃털
bytes	바이트
Valid	정상
Missing	없음
Different version	다른 버전
Read error	읽기 오류
Writes SAVE0.DAT after making a backup.	백업을 만든 뒤 SAVE0.DAT에 씁니다.
Restores the saved values.	저장된 값으로 되돌립니다.
Apply or discard the pending changes first.	먼저 대기 중인 변경을 적용하거나 버리세요.
No installed game build was found. Install the game first; every title's saves are listed below.	설치된 게임 빌드를 찾지 못했습니다. 먼저 게임을 설치하세요. 모든 타이틀의 세이브가 아래에 나옵니다.
Apply or discard the pending changes to switch build.	빌드를 바꾸려면 대기 중인 변경을 적용하거나 버리세요.
Version	버전
Prepared image	준비된 이미지
Language archive	언어 압축 파일
Executable	실행 파일
No save was found for this build's title. Start the game once, or import a save below.	이 빌드 타이틀의 세이브가 없습니다. 게임을 한 번 시작하거나 아래에서 세이브를 가져오세요.
Saves of this build's title. SAVEDATA00 is the folder the game keeps SAVE0.DAT in.	이 빌드 타이틀의 세이브입니다. SAVEDATA00은 게임이 SAVE0.DAT를 두는 폴더입니다.
Save path	세이브 경로
Savedata folder	savedata 폴더
CRC32	CRC32
SAVE0.DAT size	SAVE0.DAT 크기
This save is not valid. Restore a backup or import a save below.	이 세이브는 올바르지 않습니다. 백업을 복원하거나 아래에서 세이브를 가져오세요.
DATA Slot	DATA 슬롯
DATA 1 to 3 are the three records inside SAVE0.DAT. They are not the SAVEDATA folders.	DATA 1~3은 SAVE0.DAT 안의 기록 세 개입니다. SAVEDATA 폴더가 아닙니다.
Gold belongs to the DATA slot, not to a character.	골드는 캐릭터가 아니라 DATA 슬롯에 속합니다.
Primary character	대표 캐릭터
DATA slots	DATA 슬롯
Invalid appearance value	올바르지 않은 외형 값
A character has an invalid appearance value. Pick a color for it, then Apply Changes.	올바르지 않은 외형 값을 가진 캐릭터가 있습니다. 색을 고른 뒤 변경 적용을 누르세요.
The preview draws the default weapon, not the equipped one.	미리 보기는 장착한 무기가 아니라 기본 무기로 그립니다.
Each class is painted in five colors. A color changes hair, skin, clothing and armor together; it is the same color the game's Edit character screen sets.	직업마다 다섯 가지 색이 있습니다. 색을 바꾸면 머리카락, 피부, 옷, 갑옷이 함께 바뀌며, 게임의 캐릭터 편집 화면에서 정하는 색과 같습니다.
Character art unavailable	캐릭터 그림을 쓸 수 없음
Saves	세이브
Your SAVE0.DAT files: overview, backups, export, import and restore.	SAVE0.DAT 파일: 개요, 백업, 내보내기, 가져오기, 복원.
Characters, appearance and inventory.	캐릭터, 외형, 인벤토리.
Loading saves...	세이브 불러오는 중...
Selected save	선택한 세이브
No saves found	세이브가 없습니다
Play the game once and save, then come back. Saves are kept in the user folder's savedata folder.	게임을 한 번 플레이하고 저장한 뒤 다시 오세요. 세이브는 사용자 폴더의 savedata 폴더에 있습니다.
Valid save	정상 세이브
This save cannot be used	이 세이브는 쓸 수 없습니다
It is shown for reference only: nothing on this page will back it up or replace it.	참고용으로만 보여 줍니다. 이 페이지에서 이 세이브를 백업하거나 바꾸지 않습니다.
This save belongs to the installed game.	이 세이브는 설치된 게임의 것입니다.
Overview	개요
Save folder	세이브 폴더
CRC	CRC
File size	파일 크기
Invalid	올바르지 않음
Unreadable	읽을 수 없음
Invalid: wrong file size	올바르지 않음: 파일 크기가 다름
Invalid: not a Dragon's Crown save	올바르지 않음: Dragon's Crown 세이브가 아님
Corrupt: CRC mismatch	손상됨: CRC 불일치
Not checked	확인 안 됨
DATA Slots	DATA 슬롯
Empty	비어 있음
The Editor edits the saves of the installed game.	편집기는 설치된 게임의 세이브를 편집합니다.
Save Management	세이브 관리
Copies this SAVE0.DAT into the backup folder. The save is not changed.	이 SAVE0.DAT를 백업 폴더에 복사합니다. 세이브는 바뀌지 않습니다.
Backups	백업
Where the backups of every save are kept.	모든 세이브의 백업을 두는 곳입니다.
Folder containing SAVE0.DAT...	SAVE0.DAT가 있는 폴더...
No save is selected.	선택한 세이브가 없습니다.
The game is starting. Saves cannot be changed now.	게임이 시작되는 중입니다. 지금은 세이브를 바꿀 수 없습니다.
This save is not valid, so it cannot be backed up, exported or replaced from here.	이 세이브는 올바르지 않아서 여기서 백업, 내보내기, 교체를 할 수 없습니다.
The Editor has unapplied changes. Apply or discard them on the Editor page before you import or restore a save.	편집기에 적용하지 않은 변경이 있습니다. 세이브를 가져오거나 복원하기 전에 편집기 페이지에서 적용하거나 버리세요.
Choose an existing folder.	있는 폴더를 고르세요.
That is the selected save itself. Choose another folder.	그것은 선택한 세이브 자체입니다. 다른 폴더를 고르세요.
Exporting into the launcher's savedata folder would replace a save without a backup. Use Import instead.	런처의 savedata 폴더로 내보내면 백업 없이 세이브를 덮어쓰게 됩니다. 대신 가져오기를 쓰세요.
That folder holds a folder named SAVE0.DAT. Choose another folder.	그 폴더에는 SAVE0.DAT라는 이름의 폴더가 있습니다. 다른 폴더를 고르세요.
Save exported.	세이브를 내보냈습니다.
Could not export the save.	세이브를 내보내지 못했습니다.
This save cannot be imported.	이 세이브는 가져올 수 없습니다.
The chosen folder already has a SAVE0.DAT. Replace it with a copy of this save?	고른 폴더에 이미 SAVE0.DAT가 있습니다. 이 세이브 사본으로 바꿀까요?
Replace existing file	있는 파일 바꾸기
The file in the chosen folder is replaced; the selected save is not changed.	고른 폴더의 파일이 바뀝니다. 선택한 세이브는 바뀌지 않습니다.
Replace file...	파일 바꾸기...
Cancel export	내보내기 취소
Source	원본
Replaces	바뀌는 대상
Backup	백업
Replace the selected save with the imported SAVE0.DAT?	선택한 세이브를 가져온 SAVE0.DAT로 바꿀까요?
The selected save is backed up first.	선택한 세이브를 먼저 백업합니다.
Replace the selected save	선택한 세이브 바꾸기
Import and replace...	가져와서 바꾸기...
Import	가져오기
Save imported. The previous save was backed up.	세이브를 가져왔습니다. 이전 세이브는 백업했습니다.
Import failed.	가져오기에 실패했습니다.
the source is the selected save itself	원본이 선택한 세이브 자체입니다
the source is identical to the selected save	원본이 선택한 세이브와 똑같습니다
the selected save is no longer valid	선택한 세이브가 더 이상 올바르지 않습니다
the selected save changed on disk since it was loaded	불러온 뒤 선택한 세이브 파일이 바뀌었습니다
the import was planned for another save	다른 세이브를 위해 준비한 가져오기입니다
the import was not inspected successfully	가져오기 검사가 성공하지 않았습니다
could not back up the destination save before importing	가져오기 전에 대상 세이브를 백업하지 못했습니다
the imported save did not read back identically	가져온 세이브를 다시 읽으니 똑같지 않습니다
could not write the temporary copy	임시 사본을 쓰지 못했습니다
temporary copy did not reopen identically	임시 사본을 다시 열어 보니 똑같지 않습니다
write refused: %s	쓰기 거부됨: %s
could not replace the save: %s	세이브를 바꾸지 못했습니다: %s
reopened save failed validation: %s	다시 연 세이브가 검사를 통과하지 못했습니다: %s
unexpected size %s	예상하지 못한 크기 %s
missing DCSD magic	DCSD 표식이 없음
CRC mismatch: %s	CRC 불일치: %s
Cancel import	가져오기 취소
Replace the selected save with this backup?	선택한 세이브를 이 백업으로 바꿀까요?
Restore...	복원...
Backup restored. The previous save was backed up.	백업을 복원했습니다. 이전 세이브는 백업했습니다.
Restore failed; the selected save was not changed.	복원에 실패했습니다. 선택한 세이브는 바뀌지 않았습니다.
Details	자세히
File	파일
Backup folder	백업 폴더
Choose the folder to export SAVE0.DAT to	SAVE0.DAT를 내보낼 폴더를 고르세요
Choose the folder holding SAVE0.DAT	SAVE0.DAT가 있는 폴더를 고르세요
Open the folder, then select it. Controller: D-pad to move, A to open, B to cancel.	폴더를 연 뒤 선택하세요. 컨트롤러: 방향키로 이동, A로 열기, B로 취소.
The save changed on disk since the Editor loaded it, so the changes were not written. The Editor reloaded the save.	편집기가 불러온 뒤 세이브 파일이 바뀌어서 변경을 쓰지 않았습니다. 편집기가 세이브를 다시 불러왔습니다.
No installed game	설치된 게임 없음
Install the game on the Play page. The Saves page manages the saves of the installed game.	플레이 페이지에서 게임을 설치하세요. 세이브 페이지는 설치된 게임의 세이브를 관리합니다.
The save folders of the installed game. Choosing one never changes it.	설치된 게임의 세이브 폴더입니다. 고르기만 해서는 바뀌지 않습니다.
SAVE0.DAT file	SAVE0.DAT 파일
Folder	폴더
ZIP archive	ZIP 압축 파일
RAR archive	RAR 압축 파일
Source type	원본 종류
Format	형식
SAVE0.DAT	SAVE0.DAT
Yes	예
No	아니요
Dismiss	닫기
PS Vita saves have not been verified with Dragon's Crown Pro. The file passes the Pro checks, but the game may not read it as expected.	PS Vita 세이브는 Dragon's Crown Pro에서 검증되지 않았습니다. 파일은 Pro 검사를 통과하지만 게임이 기대대로 읽지 않을 수 있습니다.
SAVE0.DAT or ZIP archive...	SAVE0.DAT 또는 ZIP 압축 파일...
The character's level. Press Enter to confirm a typed value.	캐릭터의 레벨입니다. 입력한 값은 Enter로 확정합니다.
A character has an invalid appearance value. Fix it on the Editor page first.	올바르지 않은 외형 값을 가진 캐릭터가 있습니다. 먼저 편집기 페이지에서 고치세요.
The source could not be read.	원본을 읽지 못했습니다.
The file is too large to be a Dragon's Crown save.	Dragon's Crown 세이브라기에는 파일이 너무 큽니다.
No SAVE0.DAT was found.	SAVE0.DAT를 찾지 못했습니다.
More than one different SAVE0.DAT was found. Choose the folder or archive of a single save.	서로 다른 SAVE0.DAT가 여러 개 있습니다. 세이브 하나만 든 폴더나 압축 파일을 고르세요.
RAR archives are not opened by the launcher. Extract it first, then import the extracted folder.	런처는 RAR 압축 파일을 열지 않습니다. 먼저 푼 뒤 그 폴더를 가져오세요.
The archive could not be read as a ZIP file.	압축 파일을 ZIP으로 읽지 못했습니다.
The archive has an unsafe file path and was not opened.	압축 파일에 안전하지 않은 파일 경로가 있어 열지 않았습니다.
The archive is too large, or holds too many files, to be a single save.	세이브 하나라기에는 압축 파일이 너무 크거나 파일이 너무 많습니다.
The archive is password protected.	압축 파일에 비밀번호가 걸려 있습니다.
This PS Vita save is still encrypted. Export a decrypted SAVE0.DAT first.	이 PS Vita 세이브는 아직 암호화되어 있습니다. 먼저 복호화한 SAVE0.DAT를 내보내세요.
This is not a valid Dragon's Crown Pro SAVE0.DAT.	올바른 Dragon's Crown Pro SAVE0.DAT가 아닙니다.
PS3 layout, big-endian	PS3 구조, 빅 엔디언
PS Vita container, encrypted	PS Vita 컨테이너, 암호화됨
Not a Dragon's Crown Pro save	Dragon's Crown Pro 세이브가 아님
Dragon's Crown Pro layout	Dragon's Crown Pro 구조
Supported	지원됨
Not supported	지원 안 됨
SAVE0.DAT did not pass PS3 plaintext validation. If it is encrypted, include its matching PARAM.PFD. A valid decrypted save can be imported without it.	SAVE0.DAT가 PS3 평문 검사를 통과하지 못했습니다. 암호화되어 있다면 짝이 맞는 PARAM.PFD를 함께 넣으세요. 복호화된 정상 세이브는 그것 없이 가져올 수 있습니다.
PARAM.PFD could not be read as the description of a Dragon's Crown PS3 save.	PARAM.PFD를 Dragon's Crown PS3 세이브 설명 파일로 읽지 못했습니다.
Decryption requires a supported Dragon's Crown PS3 save directory name.	복호화하려면 지원되는 Dragon's Crown PS3 세이브 폴더 이름이 필요합니다.
SAVE0.DAT failed the integrity check against PARAM.PFD. Check that the two files come from the same unmodified save.	SAVE0.DAT가 PARAM.PFD와의 무결성 검사를 통과하지 못했습니다. 두 파일이 같은 수정되지 않은 세이브에서 나왔는지 확인하세요.
SAVE0.DAT decryption could not be completed.	SAVE0.DAT 복호화를 끝내지 못했습니다.
SAVE0.DAT has an unexpected size for a Dragon's Crown PS3 save.	SAVE0.DAT 크기가 Dragon's Crown PS3 세이브로서 예상과 다릅니다.
The PS3 plaintext checksum in SAVE0.DAT is invalid.	SAVE0.DAT의 PS3 평문 체크섬이 올바르지 않습니다.
SAVE0.DAT is missing the expected Dragon's Crown PS3 plaintext header.	SAVE0.DAT에 예상한 Dragon's Crown PS3 평문 헤더가 없습니다.
SAVE0.DAT could not be identified as a supported Dragon's Crown PS3 save.	SAVE0.DAT를 지원되는 Dragon's Crown PS3 세이브로 알아보지 못했습니다.
PARAM.PFD is not a PS3 protected-file database	PARAM.PFD는 PS3 보호 파일 데이터베이스가 아닙니다
PARAM.PFD has a version this launcher does not read	PARAM.PFD 버전을 이 런처가 읽지 못합니다
PARAM.PFD is truncated	PARAM.PFD가 잘려 있습니다
PARAM.PFD does not list SAVE0.DAT	PARAM.PFD에 SAVE0.DAT가 없습니다
PARAM.PFD has an invalid entry for SAVE0.DAT	PARAM.PFD의 SAVE0.DAT 항목이 올바르지 않습니다
SAVE0.DAT does not have the size PARAM.PFD records	SAVE0.DAT 크기가 PARAM.PFD 기록과 다릅니다
PS3 layout, big-endian (decrypted)	PS3 구조, 빅 엔디언(복호화됨)
Unsupported PS3 save layout. Supported layout versions: 36 and 38.	지원하지 않는 PS3 세이브 구조입니다. 지원하는 구조 버전: 36, 38.
detected layout version %s	감지된 구조 버전 %s
layout version %s with an unexpected header	구조 버전 %s, 헤더가 예상과 다름
layout version %s with an unexpected save structure	구조 버전 %s, 세이브 구조가 예상과 다름
The converted save failed Dragon's Crown Pro validation.	변환한 세이브가 Dragon's Crown Pro 검사를 통과하지 못했습니다.
Export PS4 save	PS4 세이브 내보내기
Export PS4 save...	PS4 세이브 내보내기...
Copies this Dragon's Crown Pro SAVE0.DAT, byte for byte, into a folder you choose.	이 Dragon's Crown Pro SAVE0.DAT를 고른 폴더에 바이트 그대로 복사합니다.
Import PS4 save	PS4 세이브 가져오기
Import PS4 save...	PS4 세이브 가져오기...
Replaces this save with a Dragon's Crown Pro SAVE0.DAT, a folder holding one, or a ZIP of it, after a confirmation. This save is backed up first.	확인을 거친 뒤 이 세이브를 Dragon's Crown Pro SAVE0.DAT나, 그것이 든 폴더나 ZIP으로 바꿉니다. 이 세이브는 먼저 백업합니다.
Import PS3 save	PS3 세이브 가져오기
Import PS3 save...	PS3 세이브 가져오기...
Converts a valid Dragon's Crown PS3 save with a supported layout, including decrypted saves from RPCS3. Encrypted saves require their matching PARAM.PFD. A valid decrypted SAVE0.DAT can be imported on its own. Your current save is backed up before replacement.	지원되는 구조의 정상 Dragon's Crown PS3 세이브를 변환합니다. RPCS3에서 복호화한 세이브도 됩니다. 암호화된 세이브는 짝이 맞는 PARAM.PFD가 필요하고, 복호화된 정상 SAVE0.DAT는 단독으로 가져올 수 있습니다. 지금 세이브는 바꾸기 전에 백업합니다.
Source encryption	원본 암호화
Decrypted using PARAM.PFD	PARAM.PFD로 복호화함
Already decrypted. PARAM.PFD is optional.	이미 복호화됨. PARAM.PFD는 없어도 됩니다.
The selected save was left unchanged.	선택한 세이브는 바뀌지 않았습니다.
Replace the selected save with the converted PS3 save?	선택한 세이브를 변환한 PS3 세이브로 바꿀까요?
This is a PS3 save. Use Import PS3 save.	PS3 세이브입니다. PS3 세이브 가져오기를 쓰세요.
This is a Dragon's Crown Pro save. Use Import PS4 save.	Dragon's Crown Pro 세이브입니다. PS4 세이브 가져오기를 쓰세요.
This is a PS Vita save, not a PS3 save. Use Import PS4 save.	PS3 세이브가 아니라 PS Vita 세이브입니다. PS4 세이브 가져오기를 쓰세요.
Open Editor	편집기 열기
Names, levels, skill points, HP and appearance are edited on the Editor page.	이름, 레벨, 스킬 포인트, HP, 외형은 편집기 페이지에서 편집합니다.
Choose the PS3 save folder containing SAVE0.DAT	SAVE0.DAT가 있는 PS3 세이브 폴더를 고르세요
For an encrypted save, keep the matching PARAM.PFD in the same folder as SAVE0.DAT.	암호화된 세이브라면 짝이 맞는 PARAM.PFD를 SAVE0.DAT와 같은 폴더에 두세요.
Choose a SAVE0.DAT or an archive of a PS4 save	SAVE0.DAT나 PS4 세이브 압축 파일을 고르세요
Choose a PS3 save ZIP or decrypted SAVE0.DAT	PS3 세이브 ZIP이나 복호화된 SAVE0.DAT를 고르세요
Save status	세이브 상태
Your current save will be backed up before it is replaced	지금 세이브는 바꾸기 전에 백업합니다
backup	개 백업
backups	개 백업
Delete...	삭제...
Delete backup	백업 삭제
This permanently deletes this backup	이 백업을 영구히 삭제합니다
Delete failed	삭제 실패
Backup deleted.	백업을 삭제했습니다.
Max HP	최대 HP
Edit Inventory	인벤토리 편집
Inventory Editor	인벤토리 편집기
Attack, durability, required level and the modifier values can be changed. Nothing is written until Apply Changes.	공격력, 내구도, 필요 레벨, 옵션 값을 바꿀 수 있습니다. 변경 적용을 누르기 전에는 아무것도 쓰지 않습니다.
Item names are unavailable because the game files could not be read.	게임 파일을 읽지 못해 아이템 이름을 쓸 수 없습니다.
Weapon	무기
Accessory	장신구
Item	아이템
Items	아이템
Items are shown as the game names them; the editor does not change them.	아이템은 게임이 부르는 이름으로 보이며, 편집기는 이름을 바꾸지 않습니다.
Other	기타
Shared storage	공용 창고
Not understood	알 수 없음
Select an item to see its details.	아이템을 고르면 자세한 내용이 보입니다.
Shared by every character in this DATA slot.	이 DATA 슬롯의 모든 캐릭터가 함께 씁니다.
This item is not understood by the editor and is kept unchanged.	편집기가 이해하지 못하는 아이템이라 그대로 둡니다.
Durability	내구도
All	전체
Attack min	최소 공격력
Attack max	최대 공격력
Rank	랭크
Loading inventory...	인벤토리 불러오는 중...
This character and DATA slot have no items.	이 캐릭터와 DATA 슬롯에는 아이템이 없습니다.
Required level	필요 레벨
Modifiers	옵션
This item has no modifiers.	이 아이템에는 옵션이 없습니다.
Name will change to	바뀔 이름
Changing modifier values can also change the item's generated name.	옵션 값을 바꾸면 아이템의 자동 이름도 바뀔 수 있습니다.
Finish or correct the number you are typing before applying.	적용하기 전에 입력 중인 숫자를 마치거나 고치세요.
The editor values and the item are out of sync; nothing was saved.	편집기 값과 아이템이 어긋났습니다. 아무것도 저장하지 않았습니다.
Game limit:	게임 한계:
Max durability exceeds the limit the game keeps.	최대 내구도가 게임이 유지하는 한계를 넘습니다.
Required level is invalid.	필요 레벨이 올바르지 않습니다.
Modifier value is outside the supported range.	옵션 값이 지원 범위를 벗어났습니다.
This item cannot be changed.	이 아이템은 바꿀 수 없습니다.
An inventory change is not valid and was not saved.	인벤토리 변경이 올바르지 않아 저장하지 않았습니다.
Unknown item %s	알 수 없는 아이템 %s
Unknown modifier %s	알 수 없는 옵션 %s
Special item (%s)	특수 아이템(%s)
Show	보기
Save archive (ZIP, RAR)	세이브 압축 파일(ZIP, RAR)
All regions	모든 지역
Backup file	백업 파일
Backup information	백업 정보
Backup time	백업 시각
Choose a backup to import	가져올 백업을 고르세요
Choose the file. Controller: D-pad to move, A to choose, B to cancel.	파일을 고르세요. 컨트롤러: 방향키로 이동, A로 선택, B로 취소.
Current save	지금 세이브
Dragon's Crown save (.DAT)	Dragon's Crown 세이브(.DAT)
Dragon's Crown save or archive (.DAT, ZIP)	Dragon's Crown 세이브나 압축 파일(.DAT, ZIP)
From	출처
Import backup	백업 가져오기
Import backup...	백업 가져오기...
Import...	가져오기...
Missing (identified by its content)	없음(내용으로 식별함)
No backup information	백업 정보 없음
No backups match this filter.	이 조건에 맞는 백업이 없습니다.
No backups of this save yet.	이 세이브의 백업이 아직 없습니다.
No backups yet. The launcher also makes one before every change it writes.	아직 백업이 없습니다. 런처는 무언가를 쓸 때마다 그 전에 백업도 하나 만듭니다.
No matching files or folders here.	여기에는 맞는 파일이나 폴더가 없습니다.
Present	있음
Region	지역
Restore a backup from any supported region.	지원되는 모든 지역의 백업을 복원합니다.
Save backup (.DAT)	세이브 백업(.DAT)
Showing {shown} of {total} backups	백업 {total}개 중 {shown}개 표시
The selected save is backed up first. The backup itself is not changed.	선택한 세이브를 먼저 백업합니다. 백업 자체는 바뀌지 않습니다.
There is no SAVE0.DAT here, but there are several .DAT files. Choose the one file to import instead.	여기에는 SAVE0.DAT가 없지만 .DAT 파일이 여러 개 있습니다. 가져올 파일 하나를 직접 고르세요.
This backup is not a single save file.	이 백업은 세이브 파일 하나가 아닙니다.
This save	이 세이브
Title ID	타이틀 ID
Unknown region	알 수 없는 지역
Unreadable (identified by its content)	읽을 수 없음(내용으로 식별함)
Unreadable backup information	백업 정보를 읽을 수 없음
Japan	일본
Europe	유럽
Asia	아시아
Asia/Hong Kong	아시아/홍콩
Korea	한국
The current HP cannot be higher than the maximum HP.	현재 HP는 최대 HP보다 클 수 없습니다.
Max durability	최대 내구도
Category	분류
Weapons / Shields	무기 / 방패
Search items...	아이템 검색...
Search	검색
Sort	정렬
Equipment level	장비 레벨
Bag	가방
This category has no items.	이 분류에는 아이템이 없습니다.
No items match the search.	검색에 맞는 아이템이 없습니다.
Home	홈
Dragon's Crown Pro PC in numbers	숫자로 보는 Dragon's Crown Pro PC
THE KINGDOM SO FAR	지금까지의 왕국
RIGHT NOW	지금
LAST 30 DAYS	지난 30일
Players online now	지금 접속 중인 플레이어
Players playing online	온라인 플레이 중인 플레이어
Open online games	열려 있는 온라인 게임
Peak players today	오늘 최다 동시 접속
TODAY	오늘
Online sessions today	오늘 온라인 세션
Online games created today	오늘 만든 온라인 게임
Players joined today	오늘 참가한 플레이어
Multiplayer sessions	멀티플레이 세션
Online sessions since launch	출시 후 온라인 세션
Players since launch	출시 후 플레이어
MOST PLAYED CLASSES	가장 많이 플레이한 직업
ONLINE LOBBY	온라인 로비
INSTALL GAME	게임 설치
MANAGE GAME	게임 관리
Live statistics unavailable	실시간 통계를 쓸 수 없음
Downloads come from GitHub releases. Multiplayer numbers are anonymous aggregate statistics from the online service.	다운로드 수는 GitHub 릴리스 기준입니다. 멀티플레이 수치는 온라인 서비스의 익명 집계 통계입니다.
Could not record the characters' integrity; nothing was applied.	캐릭터의 무결성을 기록하지 못했습니다. 아무것도 적용하지 않았습니다.
Shared resources	공용 자원
Leaderboard eligibility is tracked per character. Gold Held has its own eligibility.	리더보드 자격은 캐릭터별로 관리합니다. 보유 골드는 따로 자격을 봅니다.
This online service accepts only characters never used with gameplay cheats or gameplay Editor changes (the Inventory Editor and the Character Editor's level, HP, gold, skill points, attributes and difficulty). The Saves page shows each character's integrity.	이 온라인 서비스는 게임플레이 치트나 게임플레이 편집(인벤토리 편집기와 캐릭터 편집기의 레벨, HP, 골드, 스킬 포인트, 능력치, 난이도)을 한 번도 쓰지 않은 캐릭터만 받습니다. 세이브 페이지에서 캐릭터마다 무결성을 볼 수 있습니다.
This online service accepts only characters whose integrity is known, and it could not be read for the characters in play. The Saves page shows each character's integrity.	이 온라인 서비스는 무결성을 알 수 있는 캐릭터만 받는데, 플레이 중인 캐릭터의 무결성을 읽지 못했습니다. 세이브 페이지에서 캐릭터마다 무결성을 볼 수 있습니다.
This online service accepts only clean characters.	이 온라인 서비스는 깨끗한 캐릭터만 받습니다.
Gameplay cheats or gameplay Editor changes were used with the characters in play.	플레이 중인 캐릭터에 게임플레이 치트나 게임플레이 편집을 쓴 적이 있습니다.
This game could not report the integrity of the characters in play.	이 게임은 플레이 중인 캐릭터의 무결성을 알리지 못했습니다.
Shows a notification with the trophy's icon, name and grade while you play, when you earn one.	플레이 중 트로피를 얻으면 트로피 아이콘, 이름, 등급이 담긴 알림을 보여 줍니다.
How long each notification stays on screen, including its animation.	알림 하나가 애니메이션을 포함해 화면에 머무는 시간입니다.
Shows a sample notification and its sound. Left and right choose the grade; %s shows it. Nothing is unlocked or saved.	견본 알림과 소리를 보여 줍니다. 좌우로 등급을 고르고 %s로 보여 줍니다. 아무것도 획득하거나 저장하지 않습니다.
Test notification shown.	테스트 알림을 보여 줬습니다.
Trophy Notifications are Off.	트로피 알림이 꺼져 있습니다.
Preview Notification	알림 미리 보기
Shows a sample notification and its sound here. Nothing is unlocked or saved, and trophy progress is never read.	견본 알림과 소리를 여기서 보여 줍니다. 아무것도 획득하거나 저장하지 않으며, 트로피 진행은 읽지 않습니다.
Restore Defaults	기본값 복원
Puts the trophy notification settings back to their defaults.	트로피 알림 설정을 기본값으로 되돌립니다.
Put the trophy notification settings back to their defaults?	트로피 알림 설정을 기본값으로 되돌릴까요?
Trophy notification settings restored.	트로피 알림 설정을 복원했습니다.
Trophy earned!	트로피 획득!
Bronze Trophy (Preview)	브론즈 트로피(미리 보기)
Silver Trophy (Preview)	실버 트로피(미리 보기)
Gold Trophy (Preview)	골드 트로피(미리 보기)
Platinum Trophy (Preview)	플래티넘 트로피(미리 보기)
Leaderboards	리더보드
Compete with adventurers around the world	전 세계 모험가와 겨루기
Clean Play Only	깨끗한 플레이만
Leaderboards are part of Online Play	리더보드는 온라인 플레이의 일부입니다
Go to Online	온라인으로 가기
Cannot reach the online service right now.	지금은 온라인 서비스에 접속할 수 없습니다.
This online service does not offer Leaderboards yet.	이 온라인 서비스는 아직 리더보드를 제공하지 않습니다.
Boss Battle Parties	보스 배틀 파티
Bosses Defeated	쓰러뜨린 보스
Ranked Players	순위 플레이어
Fight All	연속 전투
Community	커뮤니티
My Records	내 기록
Most Bosses Defeated	보스 최다 처치
Fastest Boss Kill	최단 보스 처치
Boss Mastery	보스 숙련
Fastest Clear	최단 클리어
Most Clears	최다 클리어
Best Progress	최고 진행
Period	기간
Play Mode	플레이 방식
Scope	범위
Boss	보스
This Week	이번 주
This Month	이번 달
All Time	전체 기간
All Classes	모든 직업
All Difficulties	모든 난이도
All Modes	모든 방식
All Bosses	모든 보스
Solo	혼자
Solo with NPCs	NPC와 혼자
Local Co-op	로컬 협동
Online Co-op	온라인 협동
Global	전 세계
Harpy	하피
Wyvern	와이번
Doom Beetle	둠 비틀
Golem	골렘
Gazer	게이저
Pirates	해적
Minotaur	미노타우로스
Vampire	뱀파이어
Warlock	워록
Medusa	메두사
Wraith	레이스
Killer Rabbit	킬러 래빗
Kraken	크라켄
Cyclops	사이클롭스
Chimera	키메라
Gargoyle Gate	가고일 게이트
Red Dragon	레드 드래곤
Arch Demon	아크 데몬
Ancient Dragon	에인션트 드래곤
Demon Lord	마왕
Player	플레이어
Wins	승리
Time	시간
Date	날짜
Progress	진행
Clears	클리어
The online service did not answer.	온라인 서비스가 응답하지 않았습니다.
Retry	다시 시도
%s ranked players	순위 플레이어 %s명
Players Online	접속 중인 플레이어
Players in Boss Battle	보스 배틀 중인 플레이어
Most Defeated Bosses	가장 많이 쓰러뜨린 보스
Most Played Classes	가장 많이 플레이한 직업
No data yet.	아직 데이터가 없습니다.
attempts	도전
wins	승리
Online Name	온라인 이름
Character Integrity	캐릭터 무결성
Best Boss Time	최고 보스 기록
Local Records	로컬 기록
Local Best	로컬 최고
Ranked Best	순위 최고
Trophy Collection	트로피 모음
The trophy list is not available: see the Trophies page.	트로피 목록을 쓸 수 없습니다. 트로피 페이지를 보세요.
View Trophies	트로피 보기
Clean	깨끗함
Ineligible Party Member	자격 없는 파티원
Unsupported Game Version	지원하지 않는 게임 버전
Time not ranked: Native High Refresh Rate timing is not verified yet	시간 순위 제외: 고주사율 네이티브 타이밍은 아직 검증되지 않았습니다
%s matches	%s건 일치
%s result(s) waiting for the other players of the fight.	결과 %s건이 같은 전투의 다른 플레이어를 기다리는 중입니다.
Trying again in %s s	%s초 뒤 다시 시도
Share of players with a synced collection, since %s	모음을 동기화한 플레이어 비율, %s부터
Trophy %s	트로피 %s
All 20 Bosses Clears	보스 20체 클리어
All 20 Bosses: Best Progress	보스 20체: 최고 진행
All 20 Bosses: Fastest Clear	보스 20체: 최단 클리어
All 20 Bosses: Most Clears	보스 20체: 최다 클리어
All 20 bosses in one run (the game's Fight All), fastest combat time.	한 번에 보스 20체(게임의 연속 전투), 최단 전투 시간.
Average Completion	평균 달성률
Best time against one boss, at one difficulty and play mode.	한 보스, 한 난이도와 플레이 방식에서의 최고 기록.
Boss Battle Difficulties	보스 배틀 난이도
Boss Battle figures come from shared statistics, cheats included; ranked counts are clean only.	보스 배틀 수치는 치트를 포함한 공유 통계에서 나옵니다. 순위 집계는 깨끗한 것만 셉니다.
Boss Wins	보스 승리
Clean Boss Battle wins.	깨끗한 보스 배틀 승리.
Clean Trophy Unlocks	깨끗한 트로피 획득
Clear search	검색 지우기
Competitive Leaderboards show eligible results earned with clean characters. Gold Held uses shared resources' eligibility.	경쟁 리더보드는 깨끗한 캐릭터로 얻은 자격 있는 결과만 보여 줍니다. 보유 골드는 공용 자원의 자격을 따릅니다.
Completion	달성률
Connection failed	연결 실패
Different bosses defeated, out of 20.	쓰러뜨린 서로 다른 보스 수(20체 중).
Each player's shared trophy collection, older trophies included. Not proof of clean play.	플레이어마다 공유한 트로피 모음입니다. 예전 트로피도 포함되며, 깨끗한 플레이의 증거는 아닙니다.
Enable Leaderboard Participation to compete and view global rankings	겨루고 전 세계 순위를 보려면 리더보드 참가를 켜세요
Enable Participation	참가 켜기
Every result on this PC, cheats included. Only eligible results rank.	이 기기의 모든 결과입니다. 치트 포함. 자격 있는 결과만 순위에 오릅니다.
Highest Level	최고 레벨
Leaderboard Participation	리더보드 참가
Leaderboard participation is disabled	리더보드 참가가 꺼져 있습니다
Most Earned Trophies	가장 많이 얻은 트로피
Most bosses defeated in one run (Fight All).	한 번에 쓰러뜨린 보스 최다(연속 전투).
New trophies earned with clean play.	깨끗한 플레이로 새로 얻은 트로피.
No player matches this search.	검색에 맞는 플레이어가 없습니다.
No ranked players yet.	아직 순위 플레이어가 없습니다.
Clear a stage with Online Play on and a clean character to set the first record.	온라인 플레이를 켜고 깨끗한 캐릭터로 스테이지를 클리어하면 첫 기록이 됩니다.
Defeat a boss in Boss Battle with Online Play on and a clean character to set the first record.	온라인 플레이를 켜고 깨끗한 캐릭터로 보스 배틀에서 보스를 쓰러뜨리면 첫 기록이 됩니다.
Unlock a trophy with Online Play on and a clean character to set the first record.	온라인 플레이를 켜고 깨끗한 캐릭터로 트로피를 얻으면 첫 기록이 됩니다.
Trophy collections appear here once they are synced with Online Play on.	온라인 플레이를 켜고 동기화하면 트로피 모음이 여기에 나옵니다.
None of your friends is ranked here yet.	아직 여기 순위에 오른 친구가 없습니다.
Results not ranked:	순위에 오르지 않은 결과:
On: your Online name, eligible results including combat statistics, and trophy collection appear in the public Leaderboards, and you can see them. Off: you are removed from every public board and cannot view them; your records are kept for when you turn it on again.	켬: 온라인 이름, 전투 통계를 포함한 자격 있는 결과, 트로피 모음이 공개 리더보드에 나오고, 리더보드를 볼 수 있습니다. 끔: 모든 공개 순위에서 빠지고 볼 수도 없습니다. 기록은 다시 켤 때를 위해 보관합니다.
Online Play is off	온라인 플레이가 꺼져 있습니다
Online Play is required to participate in the Leaderboards	리더보드에 참가하려면 온라인 플레이가 필요합니다
Platinum Players	플래티넘 플레이어
Players	플레이어
Ranked Boss Wins	순위 보스 승리
Rarest Trophies	가장 희귀한 트로피
Runs that defeated all 20 bosses (Fight All).	보스 20체를 모두 쓰러뜨린 판(연속 전투).
Search player	플레이어 검색
Server unavailable	서버를 쓸 수 없음
Shared collections, older trophies included	공유한 모음, 예전 트로피 포함
Stages Cleared	클리어한 스테이지
Stages Played	플레이한 스테이지
Stages won: the game's own stage clear, not a loss or a stage left.	이긴 스테이지: 패배나 중도 이탈이 아닌 게임 자체의 스테이지 클리어.
Every stage that reached its end: won, lost or left.	끝까지 간 모든 스테이지: 승리, 패배, 이탈 포함.
The character's level at a clean stage end.	깨끗한 스테이지 종료 시점의 캐릭터 레벨.
The installed game's trophy list is needed	설치된 게임의 트로피 목록이 필요합니다
The online service cannot be reached right now.	지금은 온라인 서비스에 접속할 수 없습니다.
This online service needs an update for this tab.	이 탭을 보려면 온라인 서비스 업데이트가 필요합니다.
Too many requests	요청이 너무 많습니다
Top 10 Most Earned Trophies	가장 많이 얻은 트로피 Top 10
Top Trophies	상위 트로피
Top Trophy Hunters	상위 트로피 헌터
Total	합계
Trophies Shared	공유한 트로피
Trophy Hunters	트로피 헌터
Trying again...	다시 시도하는 중...
Unsupported server version	지원하지 않는 서버 버전
Update failed. Showing the last data.	업데이트 실패. 마지막 데이터를 보여 줍니다.
Updating...	업데이트하는 중...
With Leaderboard Participation on, your Online Name, eligible results (stages, level, classes, Boss Battle and combat statistics and other competitive results), your characters' names, classes and levels, your Gold Held and your trophy collection appear in public Leaderboards. Results from before you confirm are never published.	리더보드 참가를 켜면 온라인 이름, 자격 있는 결과(스테이지, 레벨, 직업, 보스 배틀, 전투 통계 등 경쟁 결과), 캐릭터 이름·직업·레벨, 보유 골드, 트로피 모음이 공개 리더보드에 나옵니다. 확인하기 전의 결과는 공개하지 않습니다.
Combat	전투
Combat Statistics	전투 통계
HP lost to hits in every stage played solo, in local co-op or online.	혼자, 로컬 협동, 온라인으로 플레이한 모든 스테이지에서 맞아서 잃은 HP.
Combat statistics appear when an adventure with a clean character ends, whether the stage was cleared or not.	깨끗한 캐릭터로 모험을 마치면, 스테이지를 클리어했든 아니든 전투 통계가 나옵니다.
No combat statistics available.	전투 통계가 없습니다.
Competitive combat records are unavailable.	경쟁 전투 기록을 쓸 수 없습니다.
Not enough gameplay data yet	아직 게임플레이 데이터가 부족합니다
Total Damage	총 피해
Highest Hit	최고 일격
Enemies Defeated	쓰러뜨린 적
Critical Hits	치명타
Total Damage Dealt	준 피해 합계
Statistic	통계
Local	로컬
Competitive	경쟁
Damage dealt to enemies, without overkill, in every stage played solo, in local co-op or online.	혼자, 로컬 협동, 온라인으로 플레이한 모든 스테이지에서 적에게 준 피해(초과 피해 제외).
The largest damage one hit dealt to an enemy.	한 번에 적에게 준 가장 큰 피해.
Enemies the game counts as defeated by the character.	게임이 캐릭터가 쓰러뜨렸다고 세는 적.
Hits the game itself marked as critical.	게임 자체가 치명타로 표시한 공격.
Local: every stage this PC played, whatever the character's integrity. Competitive: what this character did while it and the session were clean, published to the Leaderboards. Healing Done is not tracked.	로컬: 캐릭터 무결성과 상관없이 이 기기에서 플레이한 모든 스테이지. 경쟁: 캐릭터와 세션이 깨끗할 때 이 캐릭터가 한 것으로, 리더보드에 공개됩니다. 회복량은 기록하지 않습니다.
Gold Held	보유 골드
The gold each player holds now in their richest save with clean gold: a balance, not the gold earned.	플레이어마다 골드가 깨끗한 세이브 중 가장 많은 세이브에 지금 가진 골드입니다. 번 골드가 아니라 잔액입니다.
Each character's level, reached as a clean character.	깨끗한 캐릭터로 도달한 캐릭터별 레벨.
Cheats Used	치트 사용
Editor Used	편집기 사용
Cheats & Editor Used	치트와 편집기 사용
Unknown Character Integrity	캐릭터 무결성 알 수 없음
Clean Character	깨끗한 캐릭터
Clean Characters	깨끗한 캐릭터
Only clean characters qualify for competitive Leaderboards.	경쟁 리더보드에는 깨끗한 캐릭터만 오릅니다.
Names, colors and appearance changes are safe.	이름, 색, 외형 변경은 안전합니다.
Applying these changes will make this character ineligible for future competitive Leaderboard results.	이 변경을 적용하면 이 캐릭터는 앞으로 경쟁 리더보드 결과에 자격이 없어집니다.
Applying these changes will make the shared Gold Held balance ineligible.	이 변경을 적용하면 공용 보유 골드 잔액이 자격을 잃습니다.
You can keep playing with this character, including multiplayer where the server allows it.	이 캐릭터로 계속 플레이할 수 있으며, 서버가 허용하면 멀티플레이도 됩니다.
Appearance changes do not affect Leaderboard eligibility.	외형 변경은 리더보드 자격에 영향을 주지 않습니다.
Gameplay edits affect Leaderboard eligibility, not online play.	게임플레이 편집은 리더보드 자격에 영향을 줄 뿐, 온라인 플레이에는 영향이 없습니다.
Safe to edit	편집해도 안전
Gameplay edits affect competitive Leaderboards, but do not prevent normal or online play.	게임플레이 편집은 경쟁 리더보드에 영향을 주지만, 일반 플레이나 온라인 플레이는 막지 않습니다.
Name and appearance changes are always safe.	이름과 외형 변경은 언제나 안전합니다.
Affects ranking eligibility	순위 자격에 영향
Name changes do not affect Leaderboard eligibility.	이름 변경은 리더보드 자격에 영향을 주지 않습니다.
Level edits affect future competitive results.	레벨 편집은 앞으로의 경쟁 결과에 영향을 줍니다.
Skill point edits affect future competitive results.	스킬 포인트 편집은 앞으로의 경쟁 결과에 영향을 줍니다.
HP edits affect future competitive results.	HP 편집은 앞으로의 경쟁 결과에 영향을 줍니다.
Attribute edits affect future competitive results.	능력치 편집은 앞으로의 경쟁 결과에 영향을 줍니다.
Difficulty edits affect future competitive results.	난이도 편집은 앞으로의 경쟁 결과에 영향을 줍니다.
Equipment edits affect future competitive results for this character.	장비 편집은 이 캐릭터의 앞으로의 경쟁 결과에 영향을 줍니다.
Gold is shared by every character in this DATA slot; editing it affects only the Gold Held Leaderboard.	골드는 이 DATA 슬롯의 모든 캐릭터가 함께 쓰며, 편집하면 보유 골드 리더보드에만 영향을 줍니다.
This server requires clean characters. Check Character Integrity on the Saves page.	이 서버는 깨끗한 캐릭터를 요구합니다. 세이브 페이지에서 캐릭터 무결성을 확인하세요.
Gameplay edits and cheats affect future results for that character. Multiplayer follows the server's rules.	게임플레이 편집과 치트는 그 캐릭터의 앞으로의 결과에 영향을 줍니다. 멀티플레이는 서버 규칙을 따릅니다.
Eligible for competitive leaderboards	경쟁 리더보드 자격 있음
Not eligible for new competitive Leaderboard results.	새 경쟁 리더보드 결과에 자격이 없습니다.
Character integrity could not be verified	캐릭터 무결성을 확인하지 못했습니다
Shared resource integrity could not be verified	공용 자원 무결성을 확인하지 못했습니다
Clean Resources	깨끗한 자원
Gold Held is eligible	보유 골드 자격 있음
Gold Held is not eligible	보유 골드 자격 없음
Favorite Class	선호 직업
Favorite Class:	선호 직업:
Characters and Gold Held appear here once clean characters are synced with Online Play on.	온라인 플레이를 켜고 깨끗한 캐릭터를 동기화하면 캐릭터와 보유 골드가 여기에 나옵니다.
Levels from each player's synced saves, All Time. A character ranks with the level it reached while its save was clean.	플레이어마다 동기화한 세이브의 레벨, 전체 기간. 캐릭터는 세이브가 깨끗할 때 도달한 레벨로 순위에 오릅니다.
Online service version %s	온라인 서비스 버전 %s
Needed: %s	필요: %s
Search player or character	플레이어나 캐릭터 검색
Total Characters	전체 캐릭터
Ranked Characters	순위 캐릭터
Most Played Class	가장 많이 플레이한 직업
Lv %s	Lv %s
Unknown Resource Integrity	자원 무결성 알 수 없음
Reading...	읽는 중...
Online play stays available. Each character ranks on the competitive Leaderboards on its own integrity; an edited character never keeps the others out. The Saves page shows each save's characters.	온라인 플레이는 계속 쓸 수 있습니다. 캐릭터마다 자기 무결성으로 경쟁 리더보드에 오르며, 편집한 캐릭터가 있어도 다른 캐릭터는 빠지지 않습니다. 세이브 페이지에서 세이브별 캐릭터를 볼 수 있습니다.
%s ranked player	순위 플레이어 %s명
%s ranked character	순위 캐릭터 %s명
%s ranked characters	순위 캐릭터 %s명
%s match	%s건 일치
Based on %s synced collection	동기화한 모음 %s개 기준
Based on %s synced collections	동기화한 모음 %s개 기준
%s player	플레이어 %s명
%s players	플레이어 %s명
Not enough data yet	아직 데이터가 부족합니다
Show Me	내 위치 보기
You are not ranked in this category yet	이 분류에서는 아직 순위에 없습니다
No matches	일치 없음
Searching...	검색 중...
Percentage of stages played with each class	직업별로 플레이한 스테이지 비율
Percentage of characters created for each class	직업별로 만든 캐릭터 비율
MOST CREATED CLASSES	가장 많이 만든 직업
Most Played Bosses	가장 많이 플레이한 보스
Sets the game's aspect ratio and the Window size choices. Automatic matches the selected display.	게임의 화면 비율과 창 크기 선택지를 정합니다. 자동은 선택한 화면에 맞춥니다.
Automatic (Match Display)	자동 (화면에 맞춤)
True Aspect Ratio	진짜 화면 비율
Keeps the game's proportions and shows more of the stage above and below. Screens with a fixed picture stay 16:9 with black bars. Off squeezes the 16:9 picture into the shape. Available with 16:10, 4:3 and 5:4.	게임의 비율을 지키면서 무대의 위아래를 더 보여 줍니다. 그림이 고정된 화면은 16:9로 남고 검은 띠가 생깁니다. 끄면 16:9 화면을 그 모양에 맞게 눌러 넣습니다. 16:10, 4:3, 5:4에서 쓸 수 있습니다.
This game build's scene projection is not verified; True Aspect Ratio is not available for it.	이 게임 버전의 장면 투영은 검증되지 않아 진짜 화면 비율을 쓸 수 없습니다.
Enable this option to let other players on the shared server, whatever client they use, see your Online name and send you a friend request.	켜면 공유 서버의 다른 플레이어가 어떤 클라이언트를 쓰든 내 온라인 이름을 보고 친구 요청을 보낼 수 있습니다.
Other players on the shared server, whatever client they use, can see your Online name and send you a friend request.	공유 서버의 다른 플레이어가 어떤 클라이언트를 쓰든 내 온라인 이름을 보고 친구 요청을 보낼 수 있습니다.
Other client	다른 클라이언트
Unidentified client	알 수 없는 클라이언트
On-screen Controller	화면 가상 패드
Show virtual controls during gameplay, even when a physical controller is connected.	게임 중 화면에 가상 버튼을 보여 줍니다. 실제 컨트롤러가 연결돼 있어도 보입니다.
The On-screen Controller setting could not be saved.	화면 가상 패드 설정을 저장하지 못했습니다.
Show Settings Button	설정 버튼 보이기
The button at the top of the game screen that opens the game menu. When Off, the Android Back gesture or button opens it.	게임 화면 위쪽에서 게임 메뉴를 여는 버튼입니다. 끄면 안드로이드 뒤로 가기로 엽니다.
The Show Settings Button setting could not be saved.	설정 버튼 보이기 설정을 저장하지 못했습니다.
Quad Rendering	사각형 그리기 방식
Tessellation	테셀레이션
Geometry Shader	지오메트리 셰이더
Indexed Triangles (Experimental)	인덱스 삼각형 (실험적)
How Vulkan draws the game's four-cornered shapes. Default uses tessellation. Geometry Shader and Indexed Triangles are experimental routes for GPUs that draw some sprites or overlays wrong. Applies at the next game start.	Vulkan이 게임의 사각형을 그리는 방식입니다. 기본값은 테셀레이션입니다. 지오메트리 셰이더와 인덱스 삼각형은 일부 그림이나 겹친 화면이 잘못 나오는 GPU를 위한 실험적 방식입니다. 다음 게임 시작부터 적용됩니다.
Android Performance Hints	안드로이드 성능 힌트
Tells Android how much CPU time the game's simulation and rendering threads need each frame, so it can raise or lower CPU clocks. It may reduce stutter or heat on some devices. Applies at the next game start.	게임의 계산과 그리기 스레드가 프레임마다 CPU 시간을 얼마나 쓰는지 안드로이드에 알려 CPU 클럭을 올리거나 내리게 합니다. 일부 기기에서 끊김이나 발열이 줄 수 있습니다. 다음 게임 시작부터 적용됩니다.
Needs Android 13 or newer.	안드로이드 13 이상이 필요합니다.
Stop Cooking Timer	요리 시간 멈춤
Stops the cooking countdown, allowing you to cook at your own pace. Turn it off to resume the countdown.	요리 카운트다운을 멈춰 원하는 속도로 요리할 수 있습니다. 끄면 카운트다운이 이어집니다.
Undetermined history: a cheat was recorded and this character may be the one that used it.	기록 불확실: 치트가 기록됐고, 이 캐릭터가 썼을 수도 있습니다.
Identity awaiting resolution: it is settled the next time the game saves.	신원 확인 대기: 게임이 다음에 저장할 때 정해집니다.
Integrity file unavailable: the integrity data is damaged or could not be written.	기록 파일 사용 불가: 무결성 데이터가 손상됐거나 쓰지 못했습니다.
Read failure: the integrity data could not be read. Try again.	읽기 실패: 무결성 데이터를 읽지 못했습니다. 다시 시도하세요.
Incompatible version: the integrity data was written by a newer version of the launcher.	호환되지 않는 버전: 무결성 데이터가 더 새로운 런처에서 쓰였습니다.
GPU Driver	GPU 드라이버
Drivers are third-party native code that runs with the game. Import a driver package from a source you trust?	드라이버는 게임과 함께 실행되는 제3자 네이티브 코드입니다. 믿을 수 있는 곳에서 받은 드라이버 패키지를 가져올까요?
Automatic (Recommended)	자동 (추천)
System Driver	시스템 드라이버
Turnip (Mesa)	Turnip (Mesa)
Turnip Legacy (Mesa)	Turnip Legacy (Mesa)
Imported driver	가져온 드라이버
(incompatible)	(호환 안 됨)
A GPU driver failed at an earlier start	이전 시작에서 GPU 드라이버가 실패했습니다
The next game start uses:	다음 게임 시작에 쓸 드라이버:
Retry driver	드라이버 다시 시도
Reading the installed drivers...	설치된 드라이버를 읽는 중...
The installed drivers could not be listed	설치된 드라이버 목록을 불러오지 못했습니다
The game chooses its driver automatically until they are.	불러올 때까지는 게임이 드라이버를 자동으로 고릅니다.
Device information	기기 정보
Project information	프로젝트 정보
Android Port	안드로이드 포트
Support the project	프로젝트 후원
This free, open-source project is developed in my spare time.	이 무료 오픈 소스 프로젝트는 제가 여가 시간에 개발합니다.
Online Play is required to use Friends	친구 기능을 쓰려면 온라인 플레이가 필요합니다
Online Play is required to use the Lobby	로비를 쓰려면 온라인 플레이가 필요합니다
Android	안드로이드
Import Driver	드라이버 가져오기
Drivers	드라이버
More	더 보기
Last game start	마지막 게임 시작
Version:	버전:
Vendor:	제조사:
Author:	만든 사람:
Library:	라이브러리:
Package name:	패키지 이름:
Imported	가져옴
Bundled	내장
Android API	안드로이드 API
Failed at an earlier start:	이전 시작에서 실패:
Incompatible:	호환 안 됨:
Declared by its upstream for this GPU (not validated on this device):	제작자가 이 GPU를 지원한다고 밝힘 (이 기기에서는 검증되지 않음):
Compatibility unknown:	호환 여부 알 수 없음:
Confirm removal	삭제 확인
Selected	선택됨
Use	사용
Restore Automatic	자동으로 되돌리기
Restore System Driver	시스템 드라이버로 되돌리기
Incompatible with this device	이 기기와 호환되지 않음
Mesa Turnip (Adreno)	Mesa Turnip (Adreno)
Mesa PanVK (Mali)	Mesa PanVK (Mali)
Qualcomm (Adreno)	Qualcomm (Adreno)
System driver	시스템 드라이버
SoC	SoC
Requested driver	요청한 드라이버
Driver family	드라이버 계열
Driver version	드라이버 버전
Driver origin	드라이버 출처
Package SHA-256	패키지 SHA-256
Renderer profile	렌더러 프로필
Fallback reason	대체 이유
Missing features	없는 기능
Turnip Legacy	Turnip Legacy
The driver choice applies at the next game start.	드라이버 선택은 다음 게임 시작부터 적용됩니다.
The driver will be tried again at the next game start.	다음 게임 시작에 드라이버를 다시 시도합니다.
Recommended. Uses Turnip (Mesa) on Adreno 6xx and 7xx with Android 14 or newer, Turnip Legacy (Mesa) on Android 11 to 13 or after Turnip (Mesa) failed, Stable Turnip v2 with SYSMEM on Adreno 830 with Android 14 or newer, and the system driver everywhere else, Mali included. On a phone tested with this game where the system driver fails, it uses the bundled driver shown to work there.	추천합니다. 안드로이드 14 이상의 Adreno 6xx·7xx에서는 Turnip (Mesa), 안드로이드 11~13이거나 Turnip (Mesa)이 실패한 뒤에는 Turnip Legacy (Mesa), 안드로이드 14 이상의 Adreno 830에서는 SYSMEM을 쓰는 Stable Turnip v2, 그 밖에는 Mali를 포함해 시스템 드라이버를 씁니다. 이 게임으로 시험해 시스템 드라이버가 실패한 휴대폰에서는 그 기기에서 되는 것으로 확인된 내장 드라이버를 씁니다.
The Vulkan driver of your phone's own Android system.	휴대폰의 안드로이드 시스템에 들어 있는 Vulkan 드라이버입니다.
Mesa's driver for Qualcomm Adreno GPUs. It does not run on Mali.	Qualcomm Adreno GPU용 Mesa 드라이버입니다. Mali에서는 작동하지 않습니다.
Mesa's experimental driver for Arm Mali GPUs, used when you choose it or on a phone where Automatic recommends it. Results differ between builds and phones: one can work while another shows a broken picture or stops.	Arm Mali GPU용 실험적 Mesa 드라이버입니다. 직접 고르거나 자동이 추천하는 휴대폰에서 쓰입니다. 빌드와 휴대폰마다 결과가 달라, 하나는 되고 다른 하나는 화면이 깨지거나 멈출 수 있습니다.
Only drivers for your GPU family are offered. A GPU its authors declare is not a GPU tested with this game. The Drivers list shows each driver's details and why one cannot be used.	내 GPU 계열용 드라이버만 보여 줍니다. 제작자가 지원한다고 밝힌 GPU가 이 게임으로 시험한 GPU라는 뜻은 아닙니다. 드라이버 목록에서 각 드라이버의 자세한 정보와 쓸 수 없는 이유를 볼 수 있습니다.
Packages (.zip or .adpkg.zip in the AdrenoTools layout) are third-party native code: import only from sources you trust. An import never replaces a bundled driver and is used only when you choose it.	패키지(AdrenoTools 구조의 .zip 또는 .adpkg.zip)는 제3자 네이티브 코드이니 믿을 수 있는 곳에서 받은 것만 가져오세요. 가져온 드라이버는 내장 드라이버를 바꾸지 않으며, 직접 고를 때만 쓰입니다.
A driver that fails before the first frame is skipped at the next start, which uses a safe driver until you retry it or choose another. A first frame does not mean a correct picture: under Last game start you can mark its picture as correct or as a problem.	첫 화면이 나오기 전에 실패한 드라이버는 다음 시작에서 건너뛰고, 다시 시도하거나 다른 것을 고를 때까지 안전한 드라이버를 씁니다. 첫 화면이 나왔다고 그림이 올바르다는 뜻은 아닙니다. 마지막 게임 시작에서 그림이 정상인지 문제인지 표시할 수 있습니다.
For a black or broken picture, capture screen samples at one game start. That start stalls for its first seconds; the log collector downloads the samples.	화면이 검거나 깨지면 게임을 한 번 시작할 때 화면 표본을 저장하세요. 그 시작은 처음 몇 초 동안 멈칫합니다. 표본은 로그 수집기가 내려받습니다.
PanVK	PanVK
Compatibility	호환성
Android requirements	안드로이드 요구 사항
Imported drivers	가져온 드라이버
Failure recovery	실패 복구
Vulkan in use	사용 중인 Vulkan
Graphics diagnostics	그래픽 진단
Automatic	자동
Reported at the last game start:	마지막 게임 시작에서 보고됨:
Your Android	내 안드로이드
Your GPU	내 GPU
Last used driver	마지막으로 쓴 드라이버
Changes apply on the next game launch	변경은 다음 게임 실행부터 적용됩니다
Close	닫기
Driver imported	드라이버를 가져왔습니다
Use this driver	이 드라이버 사용
(failed)	(실패)
The selected driver cannot be used here, so the game will not start. Choose another one.	선택한 드라이버를 여기서 쓸 수 없어 게임이 시작되지 않습니다. 다른 드라이버를 고르세요.
Screen	화면
Capture next start	다음 시작 때 저장
Graphics diagnostics will be captured at the next game start.	다음 게임 시작에 그래픽 진단을 저장합니다.
Removed %s.	%s을(를) 삭제했습니다.
Removed %s; the driver choice is Automatic again.	%s을(를) 삭제했습니다. 드라이버 선택이 자동으로 돌아갔습니다.
Driver imported: %s.	드라이버를 가져왔습니다: %s.
The driver package was not imported: %s	드라이버 패키지를 가져오지 못했습니다: %s
The GPU driver failed at the last game start: %s	마지막 게임 시작에서 GPU 드라이버가 실패했습니다: %s
Experimental	실험적
GPUs:	GPU:
Bundled driver	내장 드라이버
(suggested for this GPU)	(이 GPU에 추천)
Suggested for this GPU (experimental, chosen by you):	이 GPU에 추천 (실험적, 직접 선택):
GPU memory mode	GPU 메모리 방식
GPU memory modes:	GPU 메모리 방식:
This driver uses SYSMEM on this GPU.	이 드라이버는 이 GPU에서 SYSMEM을 씁니다.
GPU Memory Mode	GPU 메모리 방식
GMEM (GPU Internal Memory)	GMEM (GPU 내부 메모리)
SYSMEM (System Memory)	SYSMEM (시스템 메모리)
Automatic: chooses the appropriate rendering memory mode for your GPU and driver.	자동: GPU와 드라이버에 맞는 메모리 방식을 고릅니다.
GMEM: uses the GPU's internal memory and may improve performance.	GMEM: GPU 내부 메모리를 써서 성능이 좋아질 수 있습니다.
SYSMEM: uses system memory and may prevent graphics issues with some drivers.	SYSMEM: 시스템 메모리를 써서 일부 드라이버의 그래픽 문제를 막을 수 있습니다.
(picture OK)	(화면 정상)
(picture problem)	(화면 문제)
Picture at the last start	마지막 시작의 화면
Marked correct	정상으로 표시함
Marked as a problem	문제로 표시함
Not marked	표시 안 함
Correct	정상
Problem	문제
Automatic uses it on this device:	이 기기에서 자동이 쓰는 드라이버:
The picture rating was removed.	화면 평가를 지웠습니다.
Marked as showing a correct picture.	화면이 정상이라고 표시했습니다.
Marked as showing a picture problem.	화면에 문제가 있다고 표시했습니다.
Install Game	게임 설치
(update)	(업데이트)
This update needs its base game. Install the base game first, then the update.	이 업데이트에는 본편이 필요합니다. 본편을 먼저 설치한 뒤 업데이트를 설치하세요.
This version is already installed in %s.	이 버전은 이미 %s에 설치되어 있습니다.
Keep Installation	설치 유지
Reinstall	다시 설치
Installation Location	설치 위치
Installed versions stay together, so this goes to %s. Use Move Game Installation to change it.	설치한 버전은 한곳에 모아 두므로 %s에 설치합니다. 바꾸려면 게임 설치 옮기기를 쓰세요.
Your default location, %s, cannot take this installation.	기본 위치 %s에는 설치할 수 없습니다.
Your default location is not available right now.	기본 위치를 지금 쓸 수 없습니다.
Internal storage does not have enough free space, so %s is selected.	내부 저장소의 빈 공간이 모자라 %s을(를) 골랐습니다.
No storage is available.	쓸 수 있는 저장소가 없습니다.
Required space	필요한 공간
More space needed	더 필요한 공간
Space remaining after installation	설치 후 남는 공간
A game file is 4 GB or larger and this storage uses FAT32, which cannot hold it. Choose another location.	게임 파일 중 4 GB 이상인 것이 있는데 이 저장소는 FAT32라 담을 수 없습니다. 다른 위치를 고르세요.
Your saves and settings will remain on internal storage	세이브와 설정은 내부 저장소에 남습니다
Game files are kept in a folder managed by the app and are normally removed when the app is uninstalled.	게임 파일은 앱이 관리하는 폴더에 두며, 보통 앱을 삭제하면 함께 지워집니다.
Recommended	추천
Removable storage	이동식 저장소
Read-only	읽기 전용
Cannot hold a game file of 4 GB or more (FAT32)	4 GB 이상인 게임 파일을 담을 수 없음 (FAT32)
%s more space needed	%s 더 필요
%s free	%s 남음
%s used	%s 사용
of %s	/ %s
Internal Storage	내부 저장소
SD Card	SD 카드
USB Storage	USB 저장소
Removable Storage	이동식 저장소
Ask every time	매번 묻기
Saved storage (not available now)	저장해 둔 저장소 (지금은 쓸 수 없음)
Default Installation Location	기본 설치 위치
Selected first for new installations. Every installation still asks.	새로 설치할 때 먼저 선택됩니다. 설치할 때마다 확인은 합니다.
Game Storage	게임 저장소
unavailable	사용 불가
Calculating...	계산 중...
Installed game size	설치된 게임 크기
Available space	사용 가능한 공간
Move Game Installation	게임 설치 옮기기
Moves every installed version together, without the original package. Your saves and settings stay on internal storage.	원본 패키지 없이 설치된 버전을 모두 함께 옮깁니다. 세이브와 설정은 내부 저장소에 남습니다.
Move...	옮기기...
An earlier move was interrupted. It is finished when its storage is available.	이전에 옮기던 작업이 중단됐습니다. 그 저장소를 쓸 수 있게 되면 마무리합니다.
To	옮길 곳
No other storage is available.	다른 저장소가 없습니다.
Game size	게임 크기
The game stays where it is until the copy is complete and verified.	복사와 확인이 끝날 때까지 게임은 지금 위치에 그대로 있습니다.
Move Game	게임 옮기기
Change Location	위치 바꾸기
The storage at the game's location does not hold this game installation.	게임 위치의 저장소에 이 게임 설치가 없습니다.
The game storage setting cannot be read.	게임 저장소 설정을 읽을 수 없습니다.
The SD card containing your game installation is not available.	게임이 설치된 SD 카드를 쓸 수 없습니다.
The storage containing your game installation is not available.	게임이 설치된 저장소를 쓸 수 없습니다.
Your saves and settings remain on internal storage	세이브와 설정은 내부 저장소에 남아 있습니다
Game storage unavailable	게임 저장소를 쓸 수 없음
Preparing the move	옮길 준비 중
Copying the game files	게임 파일 복사 중
Verifying the copy	복사본 확인 중
Activating the new location	새 위치 적용 중
Removing the old copy	이전 복사본 삭제 중
about %s left	약 %s 남음
Checking game storage...	게임 저장소 확인 중...
Reading the selected game...	선택한 게임을 읽는 중...
Reading the selected folder...	선택한 폴더를 읽는 중...
This game cannot be installed	이 게임은 설치할 수 없습니다
The selected storage cannot be used.	선택한 저장소를 쓸 수 없습니다.
Choose the game folder again.	게임 폴더를 다시 고르세요.
Game installation moved.	게임 설치를 옮겼습니다.
Game installation moved. The old copy is removed when its storage is available.	게임 설치를 옮겼습니다. 이전 복사본은 그 저장소를 쓸 수 있을 때 지웁니다.
Move cancelled. The game stays where it was.	옮기기를 취소했습니다. 게임은 원래 자리에 있습니다.
Not enough free space on the destination. The game stays where it was.	옮길 곳의 빈 공간이 모자랍니다. 게임은 원래 자리에 있습니다.
The destination cannot hold a game file of 4 GB or more (FAT32). The game stays where it was.	옮길 곳에 4 GB 이상인 게임 파일을 담을 수 없습니다 (FAT32). 게임은 원래 자리에 있습니다.
The storage became unavailable. The game stays where it was.	저장소를 쓸 수 없게 됐습니다. 게임은 원래 자리에 있습니다.
Finish the current operation before moving the game.	게임을 옮기기 전에 진행 중인 작업을 끝내세요.
The move failed. The game stays where it was.	옮기지 못했습니다. 게임은 원래 자리에 있습니다.
Install Again...	다시 설치...
The game files on the missing storage cannot be moved while it is absent. To play now, install the game again from its package or folder and choose the new location before anything is written.	빠진 저장소에 있는 게임 파일은 그 저장소가 없는 동안 옮길 수 없습니다. 지금 플레이하려면 패키지나 폴더로 게임을 다시 설치하고, 파일을 쓰기 전에 새 위치를 고르세요.
The installation on the missing storage is not deleted. It stays the active one until the new installation is complete, and you can remove it later when that storage is back.	빠진 저장소에 있는 설치는 지우지 않습니다. 새 설치가 끝날 때까지 그 설치가 사용 중으로 남으며, 저장소가 돌아오면 나중에 지울 수 있습니다.
The installation on %s is kept and is not transferred. You can remove it when that storage is available again.	%s에 있는 설치는 그대로 두고 옮기지 않습니다. 그 저장소를 다시 쓸 수 있을 때 지울 수 있습니다.
An earlier installation is kept on %s, which is not available. It can be removed when that storage is back.	%s에 이전 설치가 남아 있지만 지금은 쓸 수 없습니다. 저장소가 돌아오면 지울 수 있습니다.
An earlier installation is kept on %s. Removing it frees its space; your saves and settings are not affected.	%s에 이전 설치가 남아 있습니다. 지우면 공간이 생기며, 세이브와 설정에는 영향이 없습니다.
Remove the old copy of the game?	이전 게임 복사본을 지울까요?
Old game copy	이전 게임 복사본
Remove...	지우기...
Remove Old Copy	이전 복사본 지우기
Old copy removed.	이전 복사본을 지웠습니다.
The old copy could not be removed.	이전 복사본을 지우지 못했습니다.
Removing the old copy...	이전 복사본 지우는 중...)KO";

} // namespace dcp::localization

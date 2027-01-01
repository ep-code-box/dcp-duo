# DCP 작업 폴더

개발 저장소는 /Users/lastep/Code/dcp-pc 하나로 통합했습니다.
현재 브랜치는 codex/duo-fex이며 origin은 ep-code-box/dcp-duo, upstream은 saulob/dragons-crown-pro-pc입니다.
예전 android와 codex/duo-v2 버전은 Git 브랜치로 보존합니다. 별도 worktree는 없습니다.

| 경로 | 용도 |
| --- | --- |
| build/android/apk/dcp-android-release.apk | 최신 FEX APK |
| build/android/dcp-android-prev.apk | 직전 정상 APK |
| build/android/fex | 고정 버전 FEX 의존성 소스 |
| build/android/fex-out | 재생성 가능한 FEX 빌드 캐시 |
| build-android/rune-ui, icon0.png | 현재 APK 생성에 쓰는 대시보드와 아이콘 입력 |
| ../dcp-android-deps | 공용 Android 빌드 의존성 |
| ../dcp-android-assets | 게임에서 추출한 이미지와 조사 자료 |
| ../dcp-android-upstream/duo-turnip/assets | 현재 APK에 사용하는 드라이버 입력 |
| ../dcp-android-backups | 세이브 및 원본 자료 백업 |
| ../dcpport-investigate | 과거 APK·로그·설정 조사 자료. 삭제 여부 미확정 |

주변 폴더는 개발 저장소의 복사본이 아닙니다.
빌드 파일은 최신 APK와 직전 정상본을 덮어쓰며 관리하고, 소스 복구는 Git 이력을 사용합니다.
캐시에 저장된 과거 폴더 경로는 다음 빌드에서 CMake 구성으로 재생성합니다.

NDK r30, FEX 소스와 패치, Android SDK 등은 별도로 준비해야 하는 빌드 의존성입니다.

# 🗡️ The Legend of Zelda (2D Terminal Edition)
> **근데 이제 쓸모없는 것을 너무 줄인**

터미널 환경(`ncursesw`)에서 즐기는 **2D 젤다의 전설** 게임입니다.
맵 탐험, 안개 시야가 적용된 미로의 숲, 타이핑 QTE 기반의 실시간 전투(신수 4마리 · 커스 가논 4마리 · 재앙/마수 가논), 세이브/로드, TCP 소켓 기반의 **명예의 전당 랭킹 서버**까지 구현했습니다.

본 프로젝트는 **경북대학교 ELEC462 시스템 프로그래밍(001분반) Team 9** 팀 프로젝트로 진행되었습니다.

---

## 📦 사전 요구 사항

Ubuntu / WSL 환경에서 아래 패키지가 필요합니다.

```bash
sudo apt-get update
sudo apt-get install build-essential libncursesw5-dev
⚙️ 빌드 및 실행 방법
1. Clone Repository
git clone [https://github.com/sung8001/elec462-team9-2Dzelda.git](https://github.com/sung8001/elec462-team9-2Dzelda.git)
cd elec462-team9-2Dzelda
2. Build
make clean
make
빌드가 성공하면 2Dzelda(게임 클라이언트)와 rank_server(랭킹 서버) 실행 파일이 생성됩니다.
3. 실행 
랭킹 서버 실행
./rank_server 9190
게임 클라이언트 실행
./2Dzelda 127.0.0.1 9190
서버를 먼저 실행한 뒤 클라이언트를 실행해야 합니다.
서버 주소/포트 없이 ./2Dzelda로만 실행하면 로컬 명예의 전당 모드로 동작합니다.
터미널 창 크기는 86 x 26 이상을 권장합니다.
🕹️ 조작법 및 게임 방법
기본 조작키기능W A S D / 방향키 캐릭터 이동 
E 상태창 열기 / 닫기 
ESC 일시 정지 메뉴 (계속하기 / 저장하기 / 메인메뉴 / 게임종료)
Enter / Space 메뉴 선택 및 대화 넘기기
주요 게임 시스템
필드 탐험 및 스토리: 겔드 사막, 조라의 마을, 데스마운틴, 리토의 마을, 시작의 대지, 하이랄 성으로 구성된 11 x 11 월드맵
미로의 숲 & 마스터소드: 안개로 시야가 제한되는 미로에서 올바른 길을 찾아야 하며, 길을 벗어나면 입구로 되돌아갑니다. 보스 2마리 이상 처치 및 최대 체력 조건 충족 시 마스터소드를 획득할 수 있습니다.
타이핑 QTE 전투: 제한 시간 내 제시된 영어 단어를 입력해 공격 및 방어를 수행합니다. Fisher-Yates 셔플(덱) 방식을 적용해 한 바퀴(16회) 내 단어 중복 출제를 방지했습니다.
세이브 / 로드 & SIGINT 처리: 최대 3개의 세이브 슬롯을 지원하며, Ctrl+C(SIGINT) 입력 시 현재 슬롯에 자동 저장 후 안전하게 종료됩니다.
엔딩 크레딧 & 명예의 전당: 재앙 가논(1페이즈)과 마수 가논(2페이즈) 처치 시 엔딩 크레딧 재생 후 TCP 소켓으로 클리어 기록(점수, 클리어 타임, 남은 HP)을 서버에 등록합니다.
📁 프로젝트 구조2Dzelda/
├── include/
│   ├── game.h         # 플레이어/보스 구조체 및 게임 상수
│   ├── net.h          # 랭킹 서버 통신 패킷 구조체
│   └── ui.h           # UI 및 화면 출력 함수 선언
├── src/
│   ├── main.c         # 메인 루프, SIGINT 핸들링, 명예의 전당 연동
│   ├── map.c          # 월드맵 이동 판정, 미로의 숲 경로, 필드 이벤트
│   ├── battle.c       # 보스/가논/몬스터 전투 및 Fisher-Yates QTE 로직
│   ├── save.c         # 세이브/로드 시스템 (open/read/write)
│   └── ui.c           # ncursesw 기반 맵, 다이얼로그, 인트로/엔딩 연출
├── server/
│   └── rankserver.c   # TCP 소켓 기반 명예의 전당 랭킹 서버
├── Makefile           # 자동 빌드 스크립트
└── README.md
🛠️ 사용 기술
언어: C (C99)UI: ncursesw (유니코드 / 이모지 지원)
네트워크: POSIX TCP Socket
시스템 콜: open, read, write, close, stat, select, signal(SIGINT)
👥 팀원 
ELEC462 시스템 프로그래밍 001분반 - Team 9
이름 정우성 방민종
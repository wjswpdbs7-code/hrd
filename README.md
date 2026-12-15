# HRD · AIoT 개발 학습 기록

고려대학교 세종캠퍼스 과정에서 작성한 실습과 프로젝트 자료입니다. 기기 제어에서 시작해 통신, 데이터 저장, 영상 인식으로 학습 범위를 넓혔습니다.

| 순서 | 학습 자료 | 확인할 내용 |
| --- | --- | --- |
| 01 | [C와 C++](cpp_code/) · [Python](python/) | 함수, 클래스, 네이티브 확장과 실습 예제 |
| 02 | [TCP/IP](iot_tcpip/) · [Pico 서버](pico_server/) | 소켓 송수신부터 Flask 연동까지 |
| 03 | [MySQL](MYSQL/) | 밭플릭스 데이터 모델과 SQL 조회 |
| 04 | [OpenCV](opencv_ex/) | 영상의 밝기와 대비, 특징 처리 |
| 05 | [도로 관리 초기 설계](project2605/) | 요구사항과 서비스 구조. 후속 관제 구현은 아래 ABC Road로 이동합니다. |
| 06 | [Capture Trans](personal_project/capture_trans/) | 화면 인식과 번역을 연결한 개인 작업 |

## 팀 프로젝트

- **밭플릭스** · [팀 프로젝트 기록](https://github.com/Segangs/PicoTeam2) / [내 실습 사본](PicoTeam/PicoTeam/Jaeyoon/). 토양수분·수위 센서와 펌프를 연동했습니다.
- **[ABC Road](https://github.com/wjswpdbs7-code/ABC_PROJECT)** · CCTV 수집, 사고 의심 장면 표시와 관제 조치 흐름을 구현했습니다.
- **[분리수거 자동분류기](https://github.com/wjswpdbs7-code/recycling-project)** · Jetson Nano에서 모델을 검증하고 카메라를 복구했습니다.

## 실행 전 확인

각 폴더는 독립 실습입니다. 루트의 requirements.txt는 당시 Python 환경 기록입니다. MySQL 실습의 비밀번호는 MYSQL_PASSWORD 환경변수로 지정합니다. Flask 실습과 Capture Trans의 예제 설정만 복사해 로컬에서 사용하세요.

[전제윤의 전체 포트폴리오](https://github.com/wjswpdbs7-code)

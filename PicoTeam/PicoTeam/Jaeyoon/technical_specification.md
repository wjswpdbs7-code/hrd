# 냉동공조기기 지능형 이상온도 관제 시스템 기술서
**PicoTeam - 1조 기술 규격 및 시스템 아키텍처 정의서 (임베디드 및 서버 통합본)**

---

## 1. 수행목표 (Project Goal)

본 프로젝트는 전국 단위 사업장에 분산된 산업용 냉장 및 냉동 설비의 신선도를 상시 보존하고, 온도 이탈 및 장비 고장 사고로 인한 자산 변질을 예방하기 위한 **하드웨어-소프트웨어 통합형 IoT 원격 실시간 관제 시스템 구축**을 목표로 합니다.

* **듀얼코어 기반 실시간 온도 및 진단 데이터 수집**:
  - Raspberry Pi Pico 2W 단말기와 LTE Cat.M1 모뎀을 융합하여 GPRS/LTE 통신망을 수립하고, 기기 내부 전압/온도 자가진단 및 외부 온도 센서 정보를 실시간으로 수집합니다.
* **이중 통신 채널을 통한 높은 신뢰성 확보**:
  - 모의 환경을 위한 고속 TCP 소켓 수집 서버(Port 1818) 및 실제 필드 장비를 위한 RESTful HTTPS RPC API(Supabase REST API) 채널을 동시에 가동하여 하이브리드 통신 인프라를 운영합니다.
* **지능형 이상 징후 감지 규칙 엔진(Rule Engine)**:
  - 설비별 담당자가 지정한 상한 임계값(`tempUpperLimitValue`)과 유입된 온도 측정값을 실시간 비교 분석하여 상한 온도를 초과할 때 즉각 알람 로그를 적재하고 대시보드에 실시간 경보를 표출합니다.
* **통합 관제 대시보드 제공**:
  - `pywebview` 멀티프로세스 GUI를 기반으로 렌더링 스레드와 데이터 수집 데몬 프로세스를 격리하며, Chart.js 실시간 시각화, AI 도우미 챗봇 및 터미널 모니터링 뷰를 제공합니다.

---

## 2. 상세기술 (Detailed Technology)

```mermaid
graph TD
    subgraph "Embedded Device (Pico 2W)"
        A1["SensorTask (Core 0)"]
        A2["LcdTask (Core 0)"]
        A3["BootTask (Core 0)"]
        A4["DebugTask (Core 0)"]
        A5["Modem Controller (Core 1)"]
    end

    A3 -- "1. Boot Telemetry" --> B["LTE Cat.M1 Modem"]
    A5 -- "2. Period Temp & 3. Emergency Alert" --> B
    
    B -- "HTTPS POST (REST RPC)" --> C["Supabase API Gateway"]
    B -- "TCP Socket (Port 1818)" --> D["TCP Server (tcp_server.py)"]
    
    C --> E[("Supabase DB (PostgreSQL)")]
    D --> E
    
    F["Flask Web/API Server (app.py)"] -- "REST API" --> E
    G["Desktop GUI (pywebview)"] -- "Polled HTTP" --> F
```

### [1] 임베디드 단말 영역 (Embedded HW & Firmware)
* **메인 제어 장치 (MCU)**: **Raspberry Pi Pico 2W (RP2350)**
  - ARM Cortex-M33 듀얼 코어 프로세서의 자원을 활용하여 작업 부하를 두 개의 물리 코어로 완전히 격리 분산합니다.
* **실시간 임베디드 OS**: **FreeRTOS (C++ SDK 기반)**
  - 태스크 간 자원 충돌(Race Condition)을 방지하고 유기적인 멀티태스킹을 위해 우선순위 기반 태스크 스케줄링을 가동합니다.
* **주요 태스크 아키텍처 (Core 0)**:
  - **`LcdTask` (우선순위 2)**: 16x2 LCD(I2C 통신) 화면 구동 및 데이터 송수신 상태 정보 출력 (부드러운 애니메이션 처리를 위해 최상위 우선순위 할당).
  - **`BootTask` (우선순위 1)**: MCU 부팅 시 하드웨어 자가진단 수행 및 최초 1회 부팅 보고서 전송 후 메모리 반환을 위해 자가 소멸(`vTaskDelete`).
  - **`SensorTask` (우선순위 1)**: 1초 주기로 고정밀 산업용 NTC 온도 센서를 계측하고 ADC 값을 변환하여 상태를 공유.
  - **`DebugTask` (우선순위 1)**: 사용자 키보드 입력을 시리얼 포트(UART)를 통해 모뎀으로 바로 중계하는 AT 바이패스(AT Bypass) 채널 구동. 단말 통신 중에는 패킷 간섭 방지를 위해 대기(Yield) 작동.
* **Dedicated Modem Controller (Core 1)**:
  - `multicore_launch_core1` API를 사용하여 **Core 1**을 모뎀 전용 통신 코어로 완전히 분리.
  - Core 0의 태스크 실행에 영향받지 않고 독립적으로 동작하며, 기지국 RSSI 신호 체크, 30초 주기 온도 정보 송출, 5분 주기 오류 진단을 백그라운드 bare-metal 루프로 수행합니다.

### [2] 백엔드 및 클라우드 영역 (Backend & Cloud Server)
* **네트워크 다중 통신 프로토콜**:
  - **HTTPS REST RPC**: 단말기가 직접 Supabase의 REST Gateway에 접근하여 JSON 형식의 RPC 함수(`/rest/v1/rpc/t` 등)를 호출하는 경로.
  - **TCP Socket (Port 1818)**: 저전력 단순 수집 클라이언트를 위한 TCP 소켓 포트 개방 및 패킷 분석.
* **데이터베이스 (PostgreSQL Engine)**: **Supabase**
  - 회원(`users`), 기기 정보(`device`), 센서 매핑(`sensor`, `usermachine`), 실시간 측정값(`sensorvalue`), 알람 이력(`alertsend`) 테이블 설계.

### [3] 관제 화면 및 사용자 GUI 영역 (Visual Web UI)
* **데스크톱 어플리케이션**: **pywebview** 기반 멀티프로세스 렌더링.
* **실시간 대시보드**: 글래스모피즘(Glassmorphism) 및 Fluid 반응형 그리드가 결합된 어두운 톤의 미학적 웹 뷰. 
* **챗봇 & 로그 모니터**: 데이터 파싱 기반 지능형 챗봇 모듈 및 ANSI 컬러 코드로 가독성을 보장하는 TCP 소켓 로그 스트림.

---

## 3. 상세내용 (Detailed Content)

### [1] Pico 2W 부팅 자가 진단 및 보고 시퀀스 (Boot Diagnostics)
부팅 시 `BootTask`에 의해 다음 5단계 자가진단이 비동기적으로 수행됩니다.
1. **MCU 자가 진단**:
   - 내부 VSYS 전압(ADC 계측) 측정 ➡️ 임계 전압 이상 유무 확인.
   - 내부 다이(Die) 온도 센서 계측 ➡️ 칩 온도 확인.
   - Flash 메모리 무결성 테스트 ➡️ FNV-1a 해시 체크섬 비교.
   - RAM 영역 무결성 테스트 ➡️ 패턴 쓰기/읽기 대조.
2. **모뎀 전원 제어 및 SIM 인증**:
   - 모뎀 파워 온 및 기본 AT 응답 확인 ➡️ SIM 카드 정상 인식(`CPIN READY`) 체크.
3. **네트워크 등록 대기**:
   - `AT+CEREG?` 명령을 2초 주기로 폴링하여 LTE 망 등록 여부를 최대 90초간 대기 검증.
4. **진단 보고 데이터 HTTPS 전송**:
   - 진단 결과를 아래와 같은 JSON 데이터로 가공하여 Supabase 부팅 로그 수신 API(`/rest/v1/rpc/b`)로 전송합니다.
     ```json
     {
       "p_imei": "86273...",
       "p_cimi": "45005...",
       "p_voltage": 5.02,
       "p_temp": 34.25,
       "p_flash": 0,
       "p_ram": 0,
       "p_at": 0,
       "p_cpin": 0,
       "p_csq": 21,
       "p_carrier": "SKT",
       "p_temp_status": 0
     }
     ```
5. **Core 1 가동 및 태스크 소멸**:
   - 자가 진단 완료 후 `multicore_launch_core1`을 가동하고, `vTaskDelete(NULL)`을 통해 부팅 태스크의 메모리 자원을 완전히 회수합니다.

### [2] 코어 분리형 백그라운드 온도/오류 데이터 송수신 (Normal Operations)
* **Core 1 온도 전송 루프**:
  - `vSensorTask`에 의해 Core 0에서 1초 주기로 채집되는 외부 NTC 온도센서 값을 읽어옵니다.
  - 센서 회로 단선/결함 상태가 감지되면 오류 코드(`-991`, `-992` 등)를 기록합니다.
  - Core 1의 송신 루프는 30초 주기로 수집된 온도를 Supabase 수집 API(`/rest/v1/rpc/t`)로 JSON 송출합니다.
    ```json
    {"p_imei": "86273...", "p_value": -21.50}
    ```
* **Core 1 긴급 오류 모니터링 루프**:
  - 5분 주기로 Pico 2W의 입력 전압(VSYS)의 급락 또는 NTC 온도 센서 결함 감지 시, `/rest/v1/rpc/a` API를 통해 서버 측에 즉시 긴급 하드웨어 에러 알림 패킷을 보냅니다.
    ```json
    {"p_imei": "86273..."}
    ```

### [3] 관제 서버 측 이상 징후 분석 및 대시보드 리팩토링
* **인메모리 상한 임계치 필터링 엔진**:
  - 단말기(Pico 2W) 및 시뮬레이터로부터 TCP 소켓(Port 1818)이나 HTTP REST API를 통해 접수된 온도는 즉각 DB에 적재되는 동시에 Flask 백엔드단의 `get_dynamic_anomalies()` 엔진을 통과합니다.
  - 엔진은 하한 설정은 건너뛰고 오직 `usersettings` 테이블의 상한선(`tempUpperLimitValue`) 조건만 분석합니다.
  - 상한 이탈 온도가 식별되면 오늘의 경보 건수를 실시간 갱신하고, 테이블에 감지 로그를 즉각 노출합니다.
* **페이지 기반 운영 게시판 고도화**:
  - 작업 피로도를 야기하던 팝업 모달 상세 보기 구조를 전면 해체하고, 전용 상세 페이지 라우트(`/board/<post_id>`)와 `board_detail.html` 템플릿을 개발하여 모니터링 로그 기록의 보존성과 가독성을 실현하였습니다.

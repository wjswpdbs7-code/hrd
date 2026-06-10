import logging

def main():
    logging.basicConfig(level=logging.DEBUG, format="%(asctime)s - %(levelname)s - %(message)s", datefmt="%Y-%m-%d %H:%M:%S", filename="logger.log", encoding="utf-8")
    logging.debug("디버그 메세지 입니다")
    logging.info("프로그램 시작")
    logging.warning("프로그램 종료 직전 입니다")
    # 해석하면 logging.basicConfig() 함수는 로깅 시스템의 기본 구성을 설정하는 함수입니다. level 매개변수는 로깅 레벨을 설정하는 데 사용되며, 
    # format 매개변수는 로그 메시지의 형식을 지정하는 데 사용됩니다. 예시에서는 level=logging.INFO로 설정되어 있어, INFO 레벨 이상의 로그 메시지가 출력됩니다.
    # format 매개변수는 로그 메시지의 형식을 지정하는 데 사용됩니다. 예시에서는 format="%(asctime)s - %(levelname)s - %(message)s"로 설정되어 있어, 
    # 로그 메시지는 다음과 같은 형식으로 출력됩니다: "2024-06-01 12:00:00,000 - INFO - This is an info message". %(asctime)s는 로그 메시지가 기록된 시간을 나타내며, 
    # %(levelname)s는 로그 레벨을 나타내고, %(message)s는 실제 로그 메시지를 나타냅니다.
if __name__ == "__main__":
    main()


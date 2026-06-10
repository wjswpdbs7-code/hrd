import json
from pathlib import Path

def main():
    path = Path(r"/home/korea_hrd_1_12/hrd/python/data/test.json")

    with path.open("r", encoding="utf-8") as f:
        data = json.load(f)
        print(data)
        print(type(data))
        print(data["abc"])
        print(data["subject"]["korean"])

if __name__ == "__main__":
    main()



#     korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/basic$ python3.10
# Python 3.10.12 (main, Mar  3 2026, 11:56:32) [GCC 11.4.0] on linux
# Type "help", "copyright", "credits" or "license" for more information.
# Ctrl click to launch VS Code Native REPL

#  이 메세지는 파이썬 인터프리터가 실행되었음을 나타냅니다.


# korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/basic$ python3.10.12
# python3.10.12: command not found

# 이 메시지는 python3.10.12이라는 명령어가 시스템에서 인식되지 않음을 나타냅니다. 
# 이는 python3.10.12라는 실행 파일이 시스템의 PATH 환경 변수에 포함된 디렉토리에 없기 때문입니다. 
# 일반적으로, python3.10과 같은 명령어로 파이썬 인터프리터를 실행할 수 있습니다.
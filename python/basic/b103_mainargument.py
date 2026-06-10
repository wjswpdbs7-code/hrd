# int main(int argc, char* argv[])-> int:

#c에서는 main 함수에 인자로 argc와 argv가 있습니다. argc는 명령행 인자의 개수를 나타내는 정수입니다. argv는 명령행 인자를 문자열 배열로 저장하는 포인터입니다. 예시 프로그램을 실행할 때, 명령행 인자로 "program.exe arg1 arg2"를 입력하면, argc는 3이 되고, argv는 ["program.exe", "arg1", "arg2"]가 됩니다.
# 파이썬에서는 main 함수에 인자로 argc와 argv가 없습니다. 대신, sys 모듈의 argv 리스트를 사용하여 명령행 인자를 처리할 수 있습니다. 예시 프로그램을 실행할 때, 명령행 인자로 "python program.py arg1 arg2"를 입력하면, sys.argv는 ["program.py", "arg1", "arg2"]가 됩니다. 따라서, 파이썬에서는 sys.argv를 사용하여 명령행 인자를 처리할 수 있습니다.
# 실제로는 argparse 모듈을 사용하여 명령행 인자를 처리하는 것이 더 편리합니다. argparse 모듈은 명령행 인자를 쉽게 정의하고, 파싱할 수 있는 기능을 제공합니다. 예시 argparse를 사용하여 명령행 인자를 처리하는 방법은 다음과 같습니다.

import sys

def main():
    # print(sys.argv[0])
    # print(sys.argv[1]) 
    if len(sys.argv) < 2:
        print("로드할 파일을 명시하쇼")
        sys.exit()
    # with open(sys.argv[1], "r") as f:
        print("정상 작동")



if __name__ == "__main__":
    main()
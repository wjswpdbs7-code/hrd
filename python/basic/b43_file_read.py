from pathlib import Path
import sys

def main():
    path = Path("/home/korea_hrd_1_12/hrd/python/data")
    # f = open(path + "/test.txt", "w") # "w"는 쓰기 모드로 파일을 엽니다. 파일이 존재하지 않으면 새로 생성되고, 존재하면 기존 파일이 덮어쓰기 됩니다.
    # f.write("hello python programming...!\n") # 파일에 문자열을 씁니다. 예시 f.write("hello python\n")는 파일에 "hello python"라는 문자열과 줄바꿈 문자를 씁니다.
    # f.close() # 파일을 닫습니다. 파일을 닫지 않으면, 파일에 대한 변경 사항이 저장되지 않을 수 있습니다. 예시 f.close()는 파일을 닫습니다.
    with open(path / "test.txt", "r") as f: # with 문을 사용하여 파일을 열고 닫습니다. with 문은 블록이 끝나면 자동으로 파일을 닫아줍니다. 예시 with open("test.txt", "w") as f: f.write("hello python\n")는 파일을 열고, 문자열을 쓰고, 파일을 닫는 과정을 자동으로 처리합니다. with 문을 사용하면, 파일을 열고 닫는 것을 잊어버릴 위험이 줄어듭니다.
        # data = f.readlines()
        # print(data)
        # for str in data:
        #     print(str)
        # data = f.read() 
        # 파일을 읽은 후에, 파일 포인터는 파일의 끝에 위치하게 됩니다. 
        # 따라서, f.read()를 다시 호출하면, 더 이상 읽을 데이터가 없기 때문에 빈 문자열("")이 반환됩니다. 
        # 예시 f.read()를 두 번 호출하면, 첫 번째 호출에서는 파일의 모든 내용을 읽어서 data 변수에 저장하고, 
        # 두 번째 호출에서는 빈 문자열이 반환되어 data 변수에 저장됩니다. 따라서, print(data)는 빈 문자열을 출력하게 됩니다.
        # print(data)
        # data = f.readline()
        # print(data)
        # data = f.readline()
        # print(data)
        # data = f.readline()
        # print(data)

        while data := f.readline(): # 파일에서 한 줄씩 읽어서 data 변수에 저장합니다. 파일의 끝에 도달하면, readline()은 빈 문자열("")을 반환하므로, while 루프가 종료됩니다. 예시 while data := f.readline(): print(data)는 파일에서 한 줄씩 읽어서 출력하는 과정을 반복합니다.
            print(data)

    print(sys.stdin.fileno())
    print(sys.stdout.fileno())
    print(sys.stderr.fileno())
    # 이것은 파이썬에서 표준 입력(stdin), 표준 출력(stdout), 표준 오류(stderr)의 파일 디스크립터 번호를 출력하는 코드입니다. 
    # sys.stdin.fileno()는 표준 입력의 파일 디스크립터 번호를 반환하고, 
    # sys.stdout.fileno()는 표준 출력의 파일 디스크립터 번호를 반환하며,
    # sys.stderr.fileno()는 표준 오류의 파일 디스크립터 번호를 반환합니다.
    print("error message", file=sys.stderr) # 표준 오류로 메시지를 출력하는 코드입니다. 예시 print("error message", file=sys.stderr)는 "error message"라는 문자열을 표준 오류로 출력합니다. 표준 오류는 일반적으로 에러 메시지나 로그를 출력하는 데 사용됩니다.
    with open(path / "test.txt", "a", encoding="utf-8") as f:
        print("이것은 프린트로 파일을 쓴 데이터이다", file=f) # 파일 객체 f에 문자열을 출력하는 코드입니다. 예시 print("이것은 프린트로 파일을 쓴 데이터이다", file=f)는 "이것은 프린트로 파일을 쓴 데이터이다"라는 문자열을 파일 객체 f에 출력합니다. 파일 객체 f는 with 문을 사용하여 열려 있는 파일을 나타냅니다. 이 코드는 "이것은 프린트로 파일을 쓴 데이터이다"라는 문자열을 test.txt 파일에 쓰게 됩니다.
if __name__ == "__main__":
    main()


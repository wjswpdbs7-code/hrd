

#파이썬에서는 함수 정의 선언을 둘다 main 함수 상단에 하는편

def print_3_times():
    print("안녕하세요")
    print("안녕하세요")
    print("안녕하세요")
def print_n_time(value : str, n : int) -> None:
    """
    주어진 문자열을 지정된 횟수만큼 출력합니다.
    :param value: 출력할 문자열
    :param n: 출력 횟수
    """
    for i in range(n):
        print(value)

def main():
    print("첫번째 함수 호출")
    print_3_times()
    print("두번째 함수 호출")
    print_3_times()
    print("세번째 함수 호출")
    print_3_times()

    print("반복문 함수 호출")
    print_n_time("안뇽", 4) # 함수에 대한 설명(docstring)을 보려면 마우스를 



if __name__ == "__main__":
    main()

  
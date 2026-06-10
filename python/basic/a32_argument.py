

    
# def print_n_time(*value : str, n : int) -> str:
#     """
#     주어진 문자열을 지정된 횟수만큼 출력합니다.
#     :param value: 출력할 문자열
#     :param n: 출력 횟수
#     """
#     print(type(value)) # value는 튜플입니다. 예시 print_n_time("abc", "def", "ghi", n=3)에서 value는 ("abc", "def", "ghi")입니다.
#     # temp1, temp2, temp3 = value # 튜플 언패킹입니다. 예시 print_n_time("abc", "def", "ghi", n=3)에서 temp1은 "abc", temp2는 "def", temp3는 "ghi"입니다.
#     for i in range(n):
#         print(value)
#         # print("first : ", temp1, "second : ", temp2, "third : ", temp3)
#     for v in value:
#         print(v, end=" ") 
#     return "ok", n

# # 각 객체마다 

# def main():
#     print_n_time(3, "abc", "def", "ghi", "ddd") 
# if __name__ == "__main__":
#     main()

# ==========================================================================================

def print_n_time(
    n: int,
    *value: str,
) -> str:
    """_summary_
    교육용 테스트 함수이다.
    Args:
        value (str): 출력할 메세지
        n (int): 반복 출력횟수

    Returns:
        str: 에러 반환
    """
    print(type(value))
    # temp1, temp2, temp3 = value
    # (temp1, temp2, temp3) = (first, second, third)
    for i in range(n):
        print(value)
        # print("first", temp1, "sencond", temp2, "third", temp3)
        for v in value:
            print(v, end=" ")
    return "ok"


def main():
    return_var = print_n_time(3, "abc", "def", "ghi", "ddd")
    print(type(return_var))
    print(*return_var)


if __name__ == "__main__":
    main()

# return_var = print_n_time(3, "abc", "def", "ghi", "ddd") 이 부분에서 3만 썻는데 정상 출력되는
# 이유는 print_n_time 함수의 매개변수 n이 *value보다 먼저 선언되어 있기 때문입니다.
# 
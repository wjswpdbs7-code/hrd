def print_n_time(
    *value: str,
    n: int = 2, # 디폴트 매개변수에서 힌트를 줄때는 매개변수명 뒤에 콜론과 타입을 명시하는 것이 좋습니다
    k: int = 4,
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
        print("\n\n")
    print("k : ", k)
    return "ok"

def print_keyward_argument(a, b, c, d=5, *e): # 이 함수는 최소 값이 3개가 들어가야함
    print(a,b,c,d,e)

def main():
    # return_var = print_n_time("abc", "def", "ghi", "ddd")
    # return_var = print_n_time("abc", "def", "ghi", "ddd", n=4, k=8)
    # print(type(return_var))
    # print(*return_var)
    print_keyward_argument(1,2,3,4,5,6,7)


if __name__ == "__main__":
    main()

# 함수 힌트(docstring)이 안보이는 경우,

# 마지막에 o k로 반환하는데 중간에 띄어쓰기가 들어간 이유는 


# [::2]  는 리스트의 슬라이스 구문입니다. 이 구문은 리스트의 요소를 일정한 간격으로 선택하는 데 사용됩니다.
# 이것은 리스트의 시작부터 끝까지 요소를 선택하되
# 2개의 요소마다 하나씩 선택한다는 의미입니다 
# 예를들어 one_to_ten = [1,2,3,4,5,6,7,8,9,10] 이라는 리스트가 있을 때 one_to_ten[1::2]는 인덱스 1부터 시작하여 2개의 요소마다 하나씩 선택하는 것을 의미합니다.
# 인덱스 1번은 숫자 2에 해당하므로(0번은 숫자 1) one_to_ten[1::2]는 인덱스 1, 3, 5, 7, 9에 해당하는 요소들을 선택하여 출력합니다. 
# 예시 one_to_ten[1::2]는 리스트 one_to_ten의 인덱스 1부터 시작하여 2개의 요소마다 하나씩 선택하는 것을 의미합니다. 
# 따라서, one_to_ten[1::2]는 인덱스 1, 3, 5, 7, 9에 해당하는 요소들을 선택하여 출력합니다.
# [::2] 는 리스트의 슬라이스 구문입니다. 이 구문은 리스트의 요소를 일정한 간격으로 선택하는 데 사용됩니다.
# 이것은 리스트의 시작부터 끝까지 요소를 선택하되 2개의 요소마다 하나씩 선택한다는 의미입니다 
# 예를들어 one_to_ten = [1,2,3,4,5,6,7,8,9,10] 이라는 리스트가 있을 때 one_to_ten[::2]는 리스트 one_to_ten의 모든 요소를 선택하되 2개의 요소마다 하나씩 선택하는 것을 의미합니다.
# 따라서, one_to_ten[::2]는 인덱스 0, 2, 4, 6, 8에 해당하는 요소들을 선택하여 출력합니다.
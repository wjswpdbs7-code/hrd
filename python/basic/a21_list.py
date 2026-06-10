import datetime

def main():
    list_a = []
    list_b = list() 
    list_c = [1, 2, 3, 4, 5, 6]

    print(list_a, list_b, list_c) 
    print(type(list_a), type(list_b), type(list_c))
    ptime = datetime.datetime.now() # datetime 모듈의 datetime 클래스의 now() 메서드를 호출하여 현재 날짜와 시간을 반환합니다. 
    list_d = [1, 2, 3.141592, "jjy", ptime]
    print(list_d)
    list_d[3] = "kim" # 리스트의 인덱싱을 지정후 변경 가능
    print(list_d)

    list_e = [[1, 2, 3], [4, 5, 6], [7, 8, 9]] #리스트에 리스트를 넣을 수 있습니다. 
    print(list_e)

    # 두번째 리스트만 출력하고 싶을 때
    print(list_e[1]) # 리스트의 인덱싱을 사용하여 두 번째 리스트를 출력합니다. 예시 list_e[1]은 [4, 5, 6]이 됩니다.

    # 2번째 리스트의 3번째 요소를 출력하고 싶을 때
    print(list_e[1][2]) # 리스트의 인덱싱을 사용하여 두 번째 리스트의 세 번째 요소를 출력합니다. 예시 list_e[1][2]은 6이 됩니다.

    # 3번째 리스트의 1번째 요소를 변경하고자 할 때
    list_e[2][0] = 12
    print(list_e) 

if __name__ == "__main__":
    main()

 
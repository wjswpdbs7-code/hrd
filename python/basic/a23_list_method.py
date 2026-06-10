import datetime

def main():
    a_list = [1, 2, 3]
    b_list = [4, 5, 6]
    
    print(a_list + b_list) # 리스트 a_list와 b_list를 더하여 새로운 리스트를 만듭니다. 예시 [1, 2, 3] + [4, 5, 6]은 [1, 2, 3, 4, 5, 6]이 됩니다.
    #elephant sign
    print(a_list := a_list + b_list) # 리스트 a_list에 b_list를 더하여 새로운 리스트를 만들고, 그 결과를 a_list에 할당합니다. 예시 a_list := [1, 2, 3] + [4, 5, 6]은 a_list가 [1, 2, 3, 4, 5, 6]이 됩니다.
    # +는 스페셜 메서드입니다.

    # 리스트 자체를 수정
    a_list.extend(b_list) # 리스트 a_list에 b_list의 모든 요소를 추가합니다. 예시 a_list.extend([4, 5, 6])는 a_list가 [1, 2, 3, 4, 5, 6]이 됩니다.
    print(a_list)

    # * 연산자
    print(a_list * 4) # 리스트 a_list를 4번 반복하여 새로운 리스트를 만듭니다. 예시 [1, 2, 3, 4, 5, 6] * 4는 [1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6]이 됩니다.
    print(a_list.__mul__(4)) # 리스트 a_list의 __mul__() 메서드를 호출하여 리스트 a_list를 4번 반복하여 새로운 리스트를 만듭니다. 예시 [1, 2, 3, 4, 5, 6].__mul__(4)는 [1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6]이 됩니다.

    # append
    a_list.append(3) # 리스트 a_list의 끝에 3을 추가합니다. 예시 a_list.append(3)는 a_list가 [1, 2, 3, 4, 5, 6, 3]이 됩니다.
    print(a_list)

    # insert
    b_list.insert(3, 7) # 리스트 b_list의 3번째 인덱스에 7을 삽입합니다. 예시 b_list.insert(3, 7)는 b_list가 [4, 5, 6, 7]이 됩니다.
    print(b_list)

    # 삭제
    b_list.pop() # 리스트 b_list의 마지막 요소를 제거하고 반환합니다. 예시 b_list.pop()은 7을 반환하고, b_list는 [4, 5, 6]이 됩니다.
    print(b_list)
    b_list.pop(0) # 리스트 b_list의 0번째 인덱스에 있는 요소를 제거하고 반환합니다. 예시 b_list.pop(0)은 4를 반환하고, b_list는 [5, 6]이 됩니다.
    print(b_list)
    print(b_list.remove(6)) # 리스트 b_list에서 첫 번째로 나오는 6을 제거합니다. 예시 b_list.remove(6)는 b_list가 [5]이 됩니다.
    print(b_list)


    b_list = [4, 5, 6]
    # 메모리 삭제
    del b_list[2] # 리스트 b_list의 2번째 인덱스에 있는 요소를 제거합니다. 예시 del b_list[2]은 b_list가 [4, 5]이 됩니다.
    print(b_list)

    # 사용자 정의 객체 자체를 삭제하는 경우 
    list_e = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16]
    ptime = datetime.datetime.now()
    list_e.append(ptime)  # type : ignore 이그노어는 타입 힌트에서 발생하는 오류를 무시하는 데 사용됩니다
    print(list_e[16])
    # del list_e[16]
    del ptime
    print(list_e)

    # #find
    # print(b_list.index(5)) # 리스트 b_list에서 5의 인덱스를 반환합니다. 예시 b_list.index(5)는 0을 반환합니다.
    # list_b = ["a", "b", "c", "d", "e"]
    # print(list_b.index("c")) # 리스트 list_b에서 "c"의 인덱스를 반환합니다. 예시 list_b.index("c")는 2를 반환합니다
    # list_c = [*str("abcdef jjy kim")]
    # print(list_c.index("j")) # 리스트 list_c에서 "j"의 인덱스를 반환합니다. 예시 list_c.index("j")는 6을 반환합니다.
    # print(list_c)

    # #len
    # print(list_c.__len__()) # 리스트 list_c의 __len__() 메서
    # print(len(list_c)) # 리스트 list_c의 길이를 반환합니다. 예시 len(list_c)는 10을 반환합니다.

    # #in
    # print("z" in list_c) # 리스트 list_c에 "z"가 있는지 확인합니다. 예시 "z" in list_c는 False를 반환합니다.
    # print("k" in list_c) # 리스트 list_c에 "k"가 있는지 확인합니다. 예시 "k" in list_c는 True를 반환합니다.









if __name__ == "__main__":
    main()



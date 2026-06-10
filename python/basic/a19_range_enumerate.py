def main():
    list1 = ['a', 'b', 'c', 1, 2, 3] # 리스트는 여러 개의 값을 하나의 변수에 저장할 수 있는 자료형입니다. 
                                    # 리스트는 대괄호 []로 감싸서 표현하며, 각 요소는 쉼표로 구분됩니다. 
                                    # 리스트는 다양한 자료형의 요소를 포함할 수 있습니다. 예시 ['a', 'b', 'c', 1, 2, 3]는 문자열과 정수를 포함하는 리스트입니다.
    list2 = ["에이", "비", "씨", "one", "two", "three"] # 리스트는 문자열을 요소로 가질 수 있습니다. 예시 ["에이", "비", "씨"]는 문자열 "에이", "비", "씨"를 요소로 가지는 리스트입니다.
    # # 좋은 예시
    # for ele in list1: # ele는 원래 존재하는 변수명이 아니라, for문에서 새롭게 만들어지는 변수입니다. for ele in list1는 list1의 각 요소를 ele라는 변수에 할당하여 반복하는 것을 의미합니다.
    #                   # 예시 list1이 ['a', 'b', 'c', 1, 2, 3]이라면, for ele in list1는 ele가 'a', 'b', 'c', 1, 2, 3 순서로 반복됩니다.
    #     print(ele)

    # # 나쁜 예시
    # for i in range(len(list1)): # range() 함수는 지정된 범위의 숫자 시퀀스를 생성하는 내장 함수입니다. len() 함수는 리스트의 길이를 반환하는 내장 함수입니다. 따라서 range(len(list1))는 list1의 길이만큼의 숫자 시퀀스를 생성합니다. 예시 list1이 6개의 요소를 가지고 있다면 range(len(list1))는 0부터 5까지의 숫자 시퀀스를 생성합니다.
    #     print(list1[i])

    # 루프가 몇번째인지 체크 하고 싶을때
    for i, ele in enumerate(list1): # enumerate() 함수는 반복 가능한 객체를 인덱스와 함께 반환하는 내장 함수입니다. 예시 enumerate(list1)는 list1의 각 요소에 대해 (인덱스, 요소) 튜플을 반환합니다. 따라서 for i, ele in enumerate(list1)는 list1의 각 요소에 대해 인덱스 i와 요소 ele를 반복합니다.
        print(ele, i)

    for ele1, ele2 in zip(list1, list2): 
        print(ele1, ele2)
    # zip() 함수는 여러 개의 반복 가능한 객체를 병렬로 묶어주는 내장 함수입니다. 예시 zip(list1, list2)는 list1과 list2의 각 요소를 튜플로 묶어 반환합니다. 
    # 따라서 for ele1, ele2 in zip(list1, list2)는 list1과 list2의 각 요소를 ele1과 ele2에 할당하여 반복합니다.


if __name__ == "__main__":
    main()
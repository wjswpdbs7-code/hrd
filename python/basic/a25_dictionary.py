# def main():
    
#     dict_a = {}
#     dict_b = dict()
#     print(type(dict_a))
#     print(type(dict_b))

#     # set이랑 햇갈ㄹ릴 수 있는데, set은 중복을 허용하지 않는 집합입니다. dict는 key와 value의 쌍으로 이루어진 자료구조입니다.
#     set_a = {1, 2}
#     print(type(set_a))

#     a = A()
#     dict_c = {"a": 1234, "b": 879, "c": 5678, 1234: 5678, 3.14: 1.111, a: 4.444}
#     print(type(dict_c))
#     print(dict_c[a])
#     print(dict_c[3.14])
#     print(dict_c["c"])

# if __name__ == "__main__":
#     main()

#     # 코드 실행시 결과가 나오지 않는 이유는 main() 함수를 호출하지 않았기 때문입니다. main() 함수를 호출하면, 그 안에 있는 코드가 실행되어 결과가 출력됩니다. 

class A:
    pass


def main():
    dict_a = {}
    dict_b = dict()
    print(type(dict_a))
    print(type(dict_b))

    # set 이랑 해깔리수 있음.
    set_a = {1, 2}
    print(type(set_a))
    a = A()
    dict_c = {"a": 1234, "b": 897, "c": 876, 1234: 5678, 3.14: 1.111, a: 4.444, "1234": 5679}
    print(type(dict_c))
    print(dict_c)
    print(dict_c[a])
    print(dict_c[3.14])
    print(dict_c["c"])
    print(dict_c["1234"])


if __name__ == "__main__":
    main()
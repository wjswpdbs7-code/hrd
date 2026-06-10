#===========================파이썬 역시 전역변수는 지양하는 것이 좋습니다.===========================
# a = 10

# def make_20(a):
#     a = 20
#     return a

# def main():
#     # a = 10
#     global a # 전역변수를 쓰겠다 선언
#     a = make_20(a)
#     print(a) # 20 이 나오게 할라함

#===========================리스트로 감싸서 넘겨주는 방법===========================

def make_20(a):
    a[0] = 20

def main():
    a = 10
    wapper_list = [a] # 리스트로 감싸서 넘겨줌
    make_20(wapper_list)
    a = wapper_list[0] # 리스트의 첫 번째 요소를 a에 할당
    print(a) # 20이 나오게 할라함

# 리스트 이름은 값이 아닌 메모리를 다룸 

    list_a = [1, 2, 3]
    list_b = [4, 5, 6, list_a] 
    print(list_b)
# 여기서 list_b는 list_a의 값을 가지고 있는 것이 아니라 list_a가 가리키는 메모리를 가지고 있습니다.

if __name__ == "__main__":
    main()

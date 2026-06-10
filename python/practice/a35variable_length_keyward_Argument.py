    # args는 tuple(튜플)입니다
    # kargs는 dict(딕셔너리)입니다 dict{key : value, .....}

def print_n_time(*args, **kargs): # 
    '''위치 인자와 키워드 인자를 가변적으로 받는 함수입니다. *args는 위치 인자를 튜플 형태로 받고, **kargs는 키워드 인자를 딕셔너리 형태로 받습니다.
    그리고 for문을 사용하여 args와 kargs를 순회하면서 각각의 값을 출력합니다.'''
    for value in args: #
        print(value) #
    for value in kargs:# 
        print("keyward argument")
        print(value, kargs[value]) # 여기서 value는 kargs의 키(a, b, c)이고, kargs[value]는 해당 키의 값(1, 2, 3)을 나타냅니다

    for (key, value) in kargs.items(): # kargs.items()는 딕셔너리의 키와 값을 튜플 형태로 반환하는 메서드입니다.
        print(key, value)

def main():
    print_n_time(1,2,3,4,5,6, a=1, b=2, c=3) # 1,2,3,4,5,6은 args에 들어가고 a=1, b=2, c=3은 kargs에 들어갑니다. args

if __name__ == "__main__":
    main()

# 

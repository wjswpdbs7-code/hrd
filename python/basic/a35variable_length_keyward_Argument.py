    # args는 tuple(튜플)입니다
    # kargs는 dict(딕셔너리)입니다 dict{key : value, .....}

def print_n_time(*args, **kargs): # 
    for value in args: # args는 튜플이므로 for문으로 순회할 수 
        print(value)
    for value in kargs:
        print("keyward argument")
        print(value, kargs[value])

    for (key, value) in kargs.items():
        print(key, value)

def main():
    print_n_time(1,2,3,4,5,6, a=1, b=2, c=3) # 1,2,3,4,5,6은 args에 들어가고 a=1, b=2, c=3은 kargs에 들어갑니다. args

if __name__ == "__main__":
    main()

# __ 는 언더스코어라고 읽습니다. 언더스코어는 파이썬에서 특별한 의미를 가지는 식별자입니다. 


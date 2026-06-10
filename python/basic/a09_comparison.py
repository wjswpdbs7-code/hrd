def main():
    print(10 == 100) # False
    print(10 != 100) # True
    if 10 == 100: # if 10 == 100 == 0(or)1은 안됨 파이썬에서 bool타입은 True와 False입니다. 0과 1로 표현할 수 있지만, 10 == 100 == 0(or)1은 올바른 구문이 아닙니다. 
        print("10과 100은 같습니다.")
    else:
        print("10과 100은 같지 않습니다.")

if __name__ == "__main__":
    main()
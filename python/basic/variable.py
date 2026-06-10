# 파이썬 변수 타입이 동적임을 보여주는 예제입니다.

def main():
    # 선언 할 필요는 없습니다. 바로 값을 할당하면 됩니다.
    # 만약 선언하고 싶다면, int_a = int() 와 같이 할 수 있습니다.
    int_a = 10
    print(int_a) 
    print(type(int_a)) 
    int_a = "ten"
    print(int_a)
    print(type(int_a))

    # 변수명 a, b, c... thePythonClass -> 파이썬에서는 주로 snake_case 를 사용합니다. the_python_class
    # convention
    # 변수명 함수명   소문자 시작
    # 클래스명은      대문자 시작
    # biult-in       소문자 시작

if __name__ == "__main__":
    main()

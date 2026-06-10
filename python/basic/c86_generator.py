def test():
    print("test A")
    # return 0
    yield 0
    print("test B")
    yield 1

def main():
    print("main A")
    generated_func = test()
    print("main B")
    # generated_func.__next__() # test A
    # print(generated_func.__next__()) 
    print(next(generated_func))# 주로 이렇게 사용함
    print(next(generated_func))
    print(generated_func.__iter__())
    try:
        print(next(generated_func)) # StopIteration 예외 발생
    except StopIteration:
        print("Generator end")
    print("main C")

    # 이터러블한 객체는 for 루프에서 사용할 수 있는 객체입니다. 
    # __iter__, __next__ 이 두개가 존재하면 이터러블한 객체입니다.

    for re in test():
        print(re)

if __name__ == "__main__":
    main()

    # Yield는 함수의 실행을 일시 중지하고, 값을 반환하는 역할을 합니다. 다음에 함수가 호출되면, 이전에 일시 중지된 위치에서
    # 실행이 재개됩니다. 이를 통해 함수가 여러 번 호출될 때마다 상태를 유지할 수 있습니다. 
    # 예시에서는 test 함수가 처음 호출될 때 "test A"를 출력하고 0을 반환한 후 일시 중지됩니다. 
    # 다음에 호출될 때 "test B"를 출력하고 1을 반환합니다.

    # 이 코드는 test 함수를 제너레이터로 정의하여 yield 키워드를 사용하여 값을 반환하고 실행을 일시 중지합니다.
    # main 함수에서는 test 함수를 호출하여 제너레이터 객체를 생성하고, next 함수를 사용하여 제너레이터에서 값을 가져옵니다. 
    # 또한, 제너레이터가 이터러블한 객체임을 확인하고, for 루프를 사용하여 test 함수에서 반환된 값을 반복적으로 출력합니다. 
    # 실행 결과는 "main A", "test A", 0, "test B", 1, "Generator end", "main C"가 출력됩니다.

    
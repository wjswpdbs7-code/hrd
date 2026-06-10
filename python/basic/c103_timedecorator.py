from functools import wraps
import time


def runtime_check(n):
    def my_decorator(func):
        @wraps(func)
        def wrapper(*args, **kwargs):
            print(f"{func.__name__}지금 부터 {n}번 실행 평균 표시")
            start_time = time.time()
            for i in range(n):
                result = func(*args, **kwargs)
            end_time = time.time()
            print(f"평균 실행 시간은  {(end_time - start_time)/n:.3} 입니다.")
            return result
        return wrapper
    return my_decorator


@runtime_check(10)
def print_hello(n, s):
    for _ in range(n):
        s += 1
    return s


def main():
    re = print_hello(50_000_000, 10_000_000)
    print(re)


if __name__ == "__main__":
    main()

    # 이 코드는 print_hello 함수를 10번 실행하여 평균 실행 시간을 측정하는 데코레이터를 사용합니다. 
    # print_hello 함수는 n과 s를 받아서 s에 1을 n번 더하는 작업을 수행합니다.
    # main 함수에서는 print_hello 함수를 호출하여 결과를 출력합니다.
    # 데코레이터는 함수의 실행 시간을 측정하여 평균 실행 시간을 출력하는 역할을 합니다.
    # 실행 결과는 print_hello 함수의 반환값과 평균 실행 시간이 출력됩니다.
    # 예시 출력:
    # print_hello지금 부터 10번 실행 평균 표시
    # 평균 실행 시간은 0.123 입니다.
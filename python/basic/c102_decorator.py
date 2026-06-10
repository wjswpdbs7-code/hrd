from functools import wraps

# def print_hello(n,value):
#     for i in range(n):
#         print(value)
#     return 123

def hi(value):
    def decorator(func):
        def wrapper(*args, **kwargs):
            print(f"func 실행 전 코드..{value}")
            result = func(*args, **kwargs)
            print(f"func 실행 후 코드..{value}")
            return result
        return wrapper
    return decorator


@hi("hi")
def print_hello(n, v):
    for i in range(n):
        print(v)
    return 123

def main():
    print_hello(5, "hello")
    print(print_hello.__name__) # print_hello


if __name__ == "__main__":
    main()

# 이 코드는 print_hello 함수의 실행 시간을 체크하는 데코레이터입니다.

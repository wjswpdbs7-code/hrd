cnt = 0# 피보나치 수열은 0과 1로 시작하며, 이후의 수는 이전 두 수의 합으로 정의됩니다.

def fibonacci(n):
    global cnt#
    cnt += 1
    if n == 1:
        return 1
    elif n == 2:
        return 1
    else:
        return fibonacci(n-1) + fibonacci(n-2)

def main():
    global cnt
    print(fibonacci(36))
    print(f"fibonacci 함수가 실행된 횟수: {cnt}")

if __name__ == "__main__":
    main()
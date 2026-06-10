from functools import cache, lru_cache

cnt = 0

@lru_cache(maxsize=None) # 캐시의 크기를 1로 설정하여 가장 최근에 사용된 결과만 저장
def fibonacci(n):
    global cnt
    cnt += 1
    if n == 1:
        return 1
    elif n == 2:
        return 1
    else:
        return fibonacci(n-1) + fibonacci(n-2)

def main():
    global cnt
    print(fibonacci(360))
    print(f"fibonacci 함수가 실행된 횟수: {cnt}")

if __name__ == "__main__":
    main()
import random

def main():
    # 컨테이너: 컨테이너는 여러 개의 값을 담을 수 있는 자료형입니다. 예시 리스트, 튜플, 딕셔너리 등이 있습니다.

    # 컴프리헨션: 컴프리헨션은 컨테이너를 간결하게 생성하는 방법입니다. 예시 리스트 컴프리헨션, 딕셔너리 컴프리헨션 등이 있습니다.

    # 결과 for 변수 in 컨테이너
    li = [i**2+1 for i in range(100) if i % 2 == 0] # 리스트 컴프리헨션입니다. 예시 [i+1 for i in range(100) if i % 2 == 0]는 1부터 100까지의 짝수에 1을 더한 값을 담은 리스트를 반환합니다.
    print(li)
    random.shuffle(li) 
    print(li)
    print(min(li)) # 제일 작은 값을 반환합니다. 예시 [3, 1, 2].min()는 1을 반환합니다.

    print(max(li)) # 제일 큰 값을 반환합니다. 예시 [3, 1, 2].max()는 3을 반환합니다.

    print(sum(li)) # 모든 값을 더한 값을 반환합니다. 예시 [1, 2, 3].sum()는 6을 반환합니다.

    li.sort() # 리스트를 오름차순으로 정렬합니다. 예시 [3, 1, 2].sort()는 [1, 2, 3]으로 리스트를 정렬합니다.
    print(li)

    li.sort(reverse=True) # 리스트를 내림차순으로 정렬합니다. 예시 [3, 1, 2].sort(reverse=True)는 [3, 2, 1]으로 리스트를 정렬합니다.
    print(li) 

if __name__ == "__main__":
    main()


def main():
    print("안녕하세요")
    str_var = "안녕하세요"
    print(str_var[0]) # 문자열의 첫 번째 문자 출력
    print(str_var[1]) # 문자열의 두 번째 문자 출력
    print(str_var[2]) # 문자열의 세 번째 문자 출력
    print(str_var[3]) # 문자열의 네 번째 문자 출력
    print(str_var[4]) # 문자열의 다섯 번째 문자 출력
    # 문자열은 인덱싱이 가능합니다. 인덱싱이란 문자열에서 특정 위치에 있는 문자를 참조하는 것을 말합니다. 문자열의 인덱스는 0부터 시작합니다. 

    # str_var[5] = "여"  <- 이거는 안됨

    # str_var.replace("요", "여") # 문자열 str_var에서 "요"를 "여"로 바꿉니다. 예시 "안녕하세요".replace("요", "여")는 "안녕하세여"가 됩니다.

    # str_var = "안녕하세요"[:5] + "여"



    for c in str_var: 
        print(f"for 로 불러온 원소: {c}")

    # 파이썬에서 문자열은 반복문으로 순회할 수 있습니다. 예시 for c in str_var: print(c)는 문자열 str_var의 각 문자를 하나씩 출력합니다.
    
    # 파이썬에서 반복문 실제 활용 예시
    # c 형식으로 바꾼 버전
    # for(i=0; i < len(str_var); i++) {
    #     printf("%c\n", str_var[i]);
    # }
    
    str_var *= 3 # 풀어서 설명하자면, str_var = str_var * 3과 같습니다. 
    # 문자열 str_var를 3번 반복하여 새로운 문자열을 만듭니다. 예시 "안녕하세요" * 3은 "안녕하세요안녕하세요안녕하세요"가 됩니다.
    # 이제 str_var는 "안녕하세요안녕하세요안녕하세요"입니다.

    print(str_var[5:10]) # 문자열의 6번째 문자부터 10번째 문자까지 출력 
    print(str_var[-3:]) # 문자열의 마지막 3문자 출력
    print(str_var[5:10:2]) # 문자열의 6번째 문자부터 10번째 문자까지 2칸씩 출력
    print(str_var[-1::-1]) # 문자열을 역순으로 출력
    print("str_var 길이", len(str_var)) # 문자열의 길이 출력
    print("str_var 길이", str_var.__len__()) 

    # 문자열의 길이 출력 len() 함수는 문자열의 길이를 반환하는 내장 함수입니다. str_var.__len__()은 문자열 str_var의 __len__() 메서드를 호출하여 문자열의 길이를 반환합니다. 
    #len(str_var)와 str_var.__len__()은 동일한 결과를 반환합니다.

if __name__ == "__main__":
    main()


# 파이썬과  c에서의 반복문 차이점

# for문 

# for(int i = 0; i < 5; i++) {
#     printf("%d\n", i);
# }

# for i in range(5):
#     print(i)

# 

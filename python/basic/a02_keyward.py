import keyword

def main():
    print(keyword.kwlist) # 파이썬에서 예약어로 사용되는 단어들의 리스트입니다. 예약어는 변수명, 함수명 등으로 사용할 수 없습니다.

if __name__ == "__main__":
    main()
# 출력값

# ['False', 'None', 'True', 'and', 'as', 'assert', 'async', 'await', 
# 'break', 'class', 'continue', 'def', 'del', 'elif', 'else', 'except', 'finally', 
# 'for', 'from', 'global', 'if', 'import', 'in', 'is', 'lambda', 'nonlocal', 'not', 'or',
# 'pass', 'raise', 'return', 'try', 'while', 'with', 'yield']

# .kwlist 는 keyword 모듈의 예약어 리스트입니다. 예약어는 파이썬에서 특별한 의미를 가지며, 변수명이나 함수명으로 사용할 수 없습니다. 예를 들어, 
# if, for, while, def 등은 예약어입니다.

# and : 논리 연산자입니다. 두 조건이 모두 참일 때 참을 반환합니다. c에서의 &&를 의미합니다.

# as : import 문에서 모듈을 다른 이름으로 사용할 때 사용합니다.  예시 import numpy as np

# assert : 조건이 참인지 검사하는 데 사용됩니다. 조건이 거짓이면 AssertionError 예외가 발생합니다.

# async : 비동기 함수를 정의할 때 사용합니다. 

#쉽게 말해서, async로 정의된 함수는 일반 함수와 달리, 실행이 중단될 수 있으며, 다른 작업이 동시에 실행될 수 있습니다.
# 스레드에 개념과 비슷하지만, 스레드보다 가볍고 효율적입니다.

# def : 함수를 정의할 때 사용합니다. c에서의 type 식별자()와 비슷한 역할을 합니다. 예시 def my_function(): pass

# del : 객체를 삭제할 때 사용합니다. 예시 del my_variable 객체를 삭제하는 이유는 메모리를 해제하거나, 더 이상 필요하지 않은 객체를 제거하기 위함

# elif : if 문에서 여러 조건을 검사할 때 사용합니다. if 조건1: ... elif 조건2: ... else: ...

# except : try 문에서 예외를 처리할 때 사용됩니다. 직역하면 "예외를 제외하다" 라는 뜻입니다. 예시 try: ... except Exception as e: ...

# raise : 예외를 발생시킬 때 사용됩니다. 예시 raise ValueError("잘못된 값입니다.") c에서의 throw와 비슷한 역할을 합니다. 
# 예외를 발생시키는 이유는 오류 상황을 명확하게 알리거나, 특정 조건에서 프로그램의 흐름을 제어하기 위함입니다.

# from : 모듈에서 특정 이름을 가져올 때 사용됩니다. 예시 from 가져올_모듈 import 가져올_이름

# in : 시퀀스에 특정 값이 포함되어 있는지 확인할 때 사용됩니다. 예시 if x in my_list: ... 결과값을 True 또는 False로 반환합니다.

# is : 두 객체가 동일한 객체인지 확인할 때 사용됩니다. 예시 if a is b: ... 결과값을 True 또는 False로 반환합니다. c에서의 ==와 비슷하지만, 
# is는 객체의 아이덴티티를 비교하는 반면, ==는 객체의 값을 비교합니다. 예시 
#a = [1, 2, 3]
#b = [1, 2, 3]
#print(a == b) # True, 값이 같음
#print(a is b) # False, 서로 다른 객체

# lambda : 익명 함수를 정의할 때 사용됩니다. 예시 lambda x: x + 1 는 입력값 x에 1을 더하는 함수를 정의합니다. c에서의 람다 함수와 비슷한 역할을 합니다.
# inline과 비슷한 개념입니다. 간단한 함수를 한 줄로 정의할 때 유용합니다.

# not : 논리 연산자입니다. 조건이 참이면 거짓을, 거짓이면 참을 반환합니다. c에서의 !를 의미합니다. 예시 if not x: ... 는 x가 거짓일 때 실행됩니다.

# or : 논리 연산자입니다. 두 조건 중 하나라도 참이면 참을 반환합니다. c에서의 ||를 의미합니다. 
# 예시 if x > 0 or y > 0: ... 는 x가 양수이거나 y가 양수일 때 실행됩니다.

# pass : 아무 것도 하지 않는 명령어입니다. 함수나 클래스의 몸체를 비워둘 때 사용됩니다.
# 예시 def my_function(): pass 는 my_function 함수를 정의하지만, 아직 구현하지 않았다는 것을 나타냅니다.

# yield : 제너레이터 함수를 정의할 때 사용됩니다. yield는 함수의 실행을 일시 중단하고, 값을 반환한 다음, 다시 실행을 재개할 수 있게 합니다.
# 예시 
# def my_generator(): # 제너레이터란 일반 함수와 달리, 실행이 중단될 수 있으며, 다른 작업이 동시에 실행될 수 있습니다. 
#     yield 1
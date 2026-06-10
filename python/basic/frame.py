import sys

# 프레임이란 코드 실행의 단위입니다. 함수, 모듈, 클래스 등에서 각각 프레임이 생성됩니다. 프레임은 코드 객체, 로컬 변수, 전역 변수 등을 포함하는 객체입니다.

frame = sys._getframe() #  현재 프레임 객체를 가져옵니다. 현재 실행 중인 코드의 프레임입니다.
print("현재 프레임 : ", frame) # 현재 프레임
print("코드 객체 : ", frame.f_code) # 코드 객체
print("로컬 변수 : ", frame.f_locals) # 로컬 변수
print("전역 변수 : ", frame.f_globals) # 전역 변수
print("module_frame co name : ", frame.f_code.co_name) # 코드 객체의 이름
print(locals()) # 현재 프레임의 로컬 변수
print(globals()) # 현재 프레임의 전역 변수

def main():
    a = 123
    b = [3, 4, 5]
    main_frame = sys._getframe() # main 함수의 프레임 객체를 가져옵니다.
    print("main_frame co name : ", main_frame.f_code.co_name) # main 함수의 코드 객체의 이름 즉 main
    print("local 변수 : ", main_frame.f_locals) # main 함수의 로컬 변수
    print("global 변수 : ", main_frame.f_globals) # main 함수의 전역 변수

if __name__ == "__main__":
    main()
    
# 프레임이란 c언어를 가지고 파이썬에 사용할때 필요한 개념 


# 현재 프레임 :  <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 6, code <module>>

# 코드 객체 :  <code object <module> at 0x7be4ef09ad90, file "/home/korea_hrd_1_12/hrd/python/basic/frame.py", line 1>

# 로컬 변수 :  {'__name__': '__main__', '__doc__': None, '__package__': None, '__loader__': <_frozen_importlib_external.SourceFileLoader object at 0x7be4ef024d90>, '__spec__': None, '__annotations__': {}, '__builtins__': <module 'builtins' (built-in)>, '__file__': '/home/korea_hrd_1_12/hrd/python/basic/frame.py', '__cached__': None, 'sys': <module 'sys' (built-in)>, 'frame': <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 8, code <module>>}

# 전역 변수 :  {'__name__': '__main__', '__doc__': None, '__package__': None, '__loader__': <_frozen_importlib_external.SourceFileLoader object at 0x7be4ef024d90>, '__spec__': None, '__annotations__': {}, '__builtins__': <module 'builtins' (built-in)>, '__file__': '/home/korea_hrd_1_12/hrd/python/basic/frame.py', '__cached__': None, 'sys': <module 'sys' (built-in)>, 'frame': <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 9, code <module>>}

# module_frame co name :  <module>

# {'__name__': '__main__', '__doc__': None, '__package__': None, '__loader__': <_frozen_importlib_external.SourceFileLoader object at 0x7be4ef024d90>, '__spec__': None, '__annotations__': {}, '__builtins__': <module 'builtins' (built-in)>, '__file__': '/home/korea_hrd_1_12/hrd/python/basic/frame.py', '__cached__': None, 'sys': <module 'sys' (built-in)>, 'frame': <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 11, code <module>>}

# {'__name__': '__main__', '__doc__': None, '__package__': None, '__loader__': <_frozen_importlib_external.SourceFileLoader object at 0x7be4ef024d90>, '__spec__': None, '__annotations__': {}, '__builtins__': <module 'builtins' (built-in)>, '__file__': '/home/korea_hrd_1_12/hrd/python/basic/frame.py', '__cached__': None, 'sys': <module 'sys' (built-in)>, 'frame': <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 12, code <module>>}

# main_frame co name :  main

# local 변수 :  {'a': 123, 'b': [3, 4, 5], 'main_frame': <frame at 0x7be4ef145cf0, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 19, code main>}

# global 변수 :  {'__name__': '__main__', '__doc__': None, '__package__': None, '__loader__': <_frozen_importlib_external.SourceFileLoader object at 0x7be4ef024d90>, '__spec__': None, '__annotations__': {}, '__builtins__': <module 'builtins' (built-in)>, '__file__': '/home/korea_hrd_1_12/hrd/python/basic/frame.py', '__cached__': None, 'sys': <module 'sys' (built-in)>, 'frame': <frame at 0x7be4ef129c40, file '/home/korea_hrd_1_12/hrd/python/basic/frame.py', line 23, code <module>>, 'main': <function main at 0x7be4ef0e7a30>}

# 결과값 분석: 
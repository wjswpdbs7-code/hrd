# 파이썬


# 프리머티 타입은 없고 기본 타입은 built in 이다  

# 타입 변환 방법
a =10
a = float(a) # 10.0
a = str(a) # '10.0'

# isinstance는 타입 체크하는 함수
a  = 10
isinstance(a, int) # True
isinstance(a, float) # False
isinstance(a, (int, float)) # True

input() 함수는 사용자로부터 입력을 받는 함수
입력받은 값은 항상 문자열로 반환된다


리스트 : 순서가 있는 변경 가능한 컬렉션
my_list = [1, 2, 3]
my_list.append(4) # [1, 2, 3, 4]
my_list[0] # 1
my_list[1:3] # [2, 3]


my_list2 = [5, 2.2, 'hello'] # 리스트는 다양한 타입의 요소를 가질 수 있다 

리스트 컴프리헨션 : 리스트를 간결하게 생성하는 방법
squares = [x**2 for x in range(10)] # [0, 1, 4, 9, 16, 25, 36, 49, 64, 81]

이뉴머레이트 : 리스트의 요소와 인덱스를 동시에 얻을 수 있는 함수
my_list = ['a', 'b', 'c']
for index, value in enumerate(my_list):
    print(index, value)
# 0 a
# 1 b
# 2 c


람다 함수 : 익명 함수로, 간단한 함수를 한 줄로 작성할 수 있다
add = lambda x, y: x + y
add(2, 3) # 5

map 함수 : 리스트의 각 요소에 함수를 적용하는 함수
my_list = [1, 2, 3]
squared = list(map(lambda x: x**2, my_list)) # [1, 4, 9]


*은 포인터가 아니라 언패킹 연산자이다
my_list = [1, 2, 3]
print(*my_list) # 1 2 3 

행렬은 numpy 라이브러리를 사용하여 다룰 수 있다
import numpy as np
matrix = np.array([[1, 2], [3, 4]])
matrix[0, 1] # 2
matrix[:, 0] # [1, 3]

파이썬에서 오버로딩은 못하고 오버라이딩는 가능하다
class Base:
    def method(self):
        print("Base method")

class Derived(Base):
    def method(self):
        print("Derived method")

모듈은 파일 패키지는 폴더로 구성된 코드의 집합이다
import math # math 모듈을 가져온다
math.sqrt(16) # 4.0 

패키지에서 모듈을 가져오는 방법
from my_package import my_module
my_module.my_function()

예외처리 
try:
    # 예외가 발생할 수 있는 코드
except ExceptionType as e:
    # 예외가 발생했을 때 실행할 코드
else:
    # 예외가 발생하지 않았을 때 실행할 코드
finally:
    # 예외 발생 여부와 상관없이 항상 실행할 코드

argparse 모듈은 명령줄 인자를 처리하는 데 사용된다
import argparse
parser = argparse.ArgumentParser(description='Example argparse')
parser.add_argument('--count', type=int, default=0, help='Count value')
args = parser.parse_args()
print(args.count)

logging 모듈은 로그 메시지를 기록하는 데 사용된다
import logging
logging.basicConfig(level=logging.INFO)
logging.info('This is an info message')
logging.error('This is an error message')

configparser 모듈은 설정 파일을 읽고 쓰는 데 사용된다
import configparser
config = configparser.ConfigParser()
config.read('config.ini')
value = config['DEFAULT']['key']

정규 표현식은 re 모듈을 사용하여 문자열에서 패턴을 찾는 데 사용된다
import re
pattern = r'\d+' # 숫자 패턴
text = 'There are 3 cats and 4 dogs.'
matches = re.findall(pattern, text) # ['3', '4']
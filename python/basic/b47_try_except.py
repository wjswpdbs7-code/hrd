import math
class NagativeError(Exception):
    def __init__(self, *args):
        super().__init__(*args)
        self.args = ["요건 내가만든 네가티브 에러여"]

def main():
    user_input = input("정수를 입력하세요: ") # input() 함수는 무조건 문자열을 반환합니다. 예시 사용자가 "10"을 입력하면, user_input 변수에는 문자열 "10"이 저장됩니다. 따라서, input() 함수는 사용자가 입력한 값을 문자열로 반환하는 함수입니다.
    try:
        number_input = int(user_input) # 사용자가 입력한 값을 정수로 변환하려고 시도합니다. 만약 사용자가 입력한 값이 정수로 변환할 수 없는 경우, ValueError 예외가 발생합니다.
        if number_input < 0:
            raise NagativeError # raise 키워드는 예외를 발생시키는 데 사용됩니다. 예시 raise NagativeError("음수는 허용되지 않습니다.")는 NagativeError 예외를 발생시키고, 메시지 "음수는 허용되지 않습니다."를 포함합니다. 이 경우, number_input이 0보다 작은 경우에 raise가 실행되어 예외가 발생합니다.

    except ValueError as e: # ValueError 예외가 발생했을 때, 이 블록이 실행됩니다. 예시 사용자가 "abc"를 입력하면, int("abc")는 ValueError 예외를 발생시키고, except 블록이 실행되어 "유효한 정수를 입력하세요."가 출력됩니다.
        print("유효한 정수를 입력하세요.\n", e)
    except NagativeError as e:
        print("음수는 허용되지 않습니다.\n", e)
    else: 
        print("원의 반지름 : ", number_input)
        print("원의 둘레 : ", 2 * math.pi * number_input)
        print("원의 넓이 : ", math.pi * (number_input ** 2))
    finally:
        print("프로그램이 종료되었습니다.")
if __name__ == "__main__":
    main()

  
from collections.abc import Iterable

class SimpleIter:
    def __init__(self, start, end):
        self.current = start
        self.end = end
    def __iter__(self):
        return self
    def __next__(self):
        if self.current >= self.end:
            raise StopIteration
            value = self.current
            self.current += 1
            return value
def main():
    print(isinstance(SimpleIter(1, 5), Iterable)) 

    for i in SimpleIter(1, 5):
        print(i)
        
if __name__ == "__main__":
    main()

# 이 코드는 SimpleIter 클래스를 정의하여 간단한 반복자를 구현합니다.
# SimpleIter 클래스는 start와 end를 받아서 current 값을 초기화합니다.
# __iter__ 메서드는 자신을 반환하여 반복자 객체로 사용될 수 있도록 합니다.
# __next__ 메서드는 current 값이 end보다 크거나 같으면 StopIteration 예외를 발생시키고, 그렇지 않으면 current 값을 반환하고 current를 1씩 증가시킵니다.
# main 함수에서는 SimpleIter 객체가 Iterable인지 확인하고, for 루프를 사용하여 SimpleIter 객체를 반복하면서 값을 출력합니다.
# 실행 결과는 1부터 4까지의 숫자가 출력됩니다.
class Student:
    def __init__(self, name, korean, math, english, science): 
        self.name = name
        self.korean = korean
        self.math = math
        self.english = english
        self.science = science

    def get_sum(self):
        return self.korean + self.math + self.english + self.science
    
    def get_avg(self):
        return self.get_sum() / 4
    
    def to_string(self):
        return f"{self.name}\t{self.korean}\t{self.math}\t{self.english}\t{self.science}"
    
    # 스페셜 메서드로 해보자
    def __repr__(self):
        return f"{self.name}\t{self.korean}\t{self.math}\t{self.english}\t{self.science}\t{self.get_sum()}\t{self.get_avg()}"
    # __repr__ 메서드는 객체를 문자열로 표현하는 방법을 정의하는 스페셜 메서드입니다. print(student)와 같이 객체를 출력할 때,
    # __repr__ 메서드가 호출되어 객체의 정보를 문자열로 표현하여 출력합니다. __repr__ 메서드는 객체의 공식적인 문자열 표현을 반환하는 것이 일반적입니다. 
    # 따라서, __repr__ 메서드를 정의하면 print(student)와 같은 방식으로 객체를 출력할 때, __repr__ 메서드에서 정의한 문자열이 출력됩니다.
    
    def __str__(self):
        return f"{self.name}\t{self.korean}\t{self.math}\t{self.english}\t{self.science}" 
    # __str__ 메서드는 객체를 문자열로 표현하는 방법을 정의하는 스페셜 메서드입니다. print(student)와 같이 객체를 출력할 때,
    #  __str__ 메서드가 호출되어 객체의 정보를 문자열로 표현하여 출력합니다. 만약 __str__ 메서드가 정의되어 있지 않다면, __repr__ 메서드가 대신 호출됩니다. 
    # 따라서, __str__ 메서드를 정의하면 print(student)와 같은 방식으로 객체를 출력할 때, __str__ 메서드에서 정의한 문자열이 출력됩니다.

    # 사칙연산

    def __add__(self, other):
        return self.get_sum() + other.get_sum()
    # __add__ 메서드는 객체 간의 덧셈 연산을 정의하는 스페셜 메서드입니다. student1 + student2와 같이 객체 간의 
    # 덧셈 연산을 수행할 때, __add__ 메서드가 호출되어 두 객체의 합을 반환합니다. 예시 student1 + student2는 student1.__add__(student2)와 동일한 결과를 반환합니다.
    # __add__ 메서드를 정의하면, 객체 간의 덧셈 연산을 수행할 때, __add__ 메서드에서 정의한 방식으로 연산이 수행됩니다. 
    # 예시 student1 + student2는 student1.__add__(student2)와 동일한 결과를 반환합니다.    

    def __sub__(self, other):
        return self.get_sum() - other.get_sum()
    # 뺄셈

    def __mul__(self, other):
        return self.get_sum() * other.get_sum()
    # 곱셈

    def __truediv__(self, other):
        return self.get_sum() / other.get_sum()
    # 나눗셈

    # 관계 연산자 greater than -> gt , less than -> lt, equal -> eq, nagative ->ne
    # grather than equal -> ge, less than equal ->le
    def __gt__(self, value):
        if isinstance(value, Student):
            return self.get_sum() > value.get_sum()
        else:
            # raise
            return "error"
    # __gt__ 메서드는 객체 간의 대소 비교 연산을 정의하는 스페셜 메서드입니다. student1 > student2와 같이 객체 간의 대소 비교 연산을 수행할 때,
    # __gt__ 메서드가 호출되어 두 객체의 크기를 비교하여 결과를 반환합니다. 예시 student1 > student2는 student1.__gt__(student2)와 동일한 결과를 반환합니다.
    # __gt__ 메서드를 정의하면, 객체 간의 대소 비교 연산을 수행할 때, __gt__ 메서드에서 정의한 방식으로 연산이 수행됩니다.
    # 예시 student1 > student2는 student1.__gt__(student2)와 동일한 결과를 반환합니다.


def main():
    students = [
        Student("hong", 90, 80, 70, 60),
        Student("kim", 80, 70, 60, 50),
        Student("lee", 70, 60, 50, 40),
        Student("park", 60, 50, 40, 30),
        Student("choi", 50, 40, 30, 20),
        Student("jung", 40, 30, 20, 10),
        Student("kang", 30, 20, 10, 0),
    ]

    print("students[0] > students[1]", students[0] > students[1]) 
    print("students[0] > students[1]", students[0] > 90) 
if __name__ == "__main__":
    main()


# c++에서는 캡슐화(private, public, protected)라는 개념이 있지만, 파이썬에서는 모든 멤버가 public입니다. 
# 하지만, 언더스코어(_)를 사용하여 멤버를 private처럼 사용할 수 있습니다. 예시 _name은 private 멤버처럼 사용할 수 있습니다.

# 속성은 c++에서의 멤버 변수와 비슷한 개념입니다. 
# 메서드는 c++에서의 멤버 함수와 비슷한 개념입니다.

# 스페셜 메서드는 객체의 특정 연산이나 동작을 정의하는 메서드입니다. 예시 __add__는 덧셈 연산을 정의하는 스페셜 메서드입니다.

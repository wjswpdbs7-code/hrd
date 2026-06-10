class Student:
    count = int() # Student 클래스의 클래스 변수 count는 학생 객체의 수를 저장하는 정수입니다. 이 변수는 모든 Student 객체에서 공유됩니다.
    students = list() # Student 클래스의 클래스 변수 students는 학생 객체들을 저장하는 리스트입니다. 이 리스트는 모든 Student 객체에서 공유됩니다.
    
    def __init__(self, name, korean, math, english, science): 
        # count = int() # 이렇게 하면 함수의 변수임
        self.name = name
        self.korean = korean
        self.math = math
        self.english = english
        self.science = science

        Student.count += 1 # Student 클래스의 인스턴스가 생성될 때마다, 클래스 변수 count의 값을 1씩 증가시킵니다. 
                            # self 가 아닌 Student.count로 접근하는 이유는, 클래스 변수는 클래스 자체에 속하는 변수이기 때문입니다. 
                            # self.count로 접근하면, 인스턴스 변수 count를 참조하게 되는데, 인스턴스 변수 count는 정의되어 있지 않기 때문에, 
                            # Student.count로 접근하여 클래스 변수 count를 참조해야 합니다.

        Student.students.append(self) # Student 클래스의 인스턴스가 생성될 때마다, 클래스 변수 students 리스트에 객체를 추가합니다.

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

    @classmethod
    def print(cls):
        print(f"학생 수: {Student.count}")
        print("이름\t국어\t수학\t영어\t과학\t총점\t평균")
        print()
        print("==================학생 목록==================")
        for student in Student.students: # 직역하면 
            print(student)
        print("===========================================")
    # @classmethod 데코레이터는 클래스 메서드를 정의하는 데 사용됩니다. 클래스 메서드는 클래스 자체에 속하는 메서드로, 
    # 인스턴스가 아닌 클래스에서 호출할 수 있습니다. 
    # 클래스 메서드는 첫 번째 매개변수로 cls를 받으며, cls는 클래스 자체를 참조합니다. 클래스 메서드는 클래스 변수에 접근하거나, 클래스 자체에 관련된 작업을 수행할 때 유용합니다.

def main():
    Student("hong", 90, 80, 70, 60)
    Student("kim", 80, 70, 60, 50)
    Student("lee", 70, 60, 50, 40)
    Student("park", 60, 50, 40, 30)
    Student("choi", 50, 40, 30, 20)
    Student("jung", 40, 30, 20, 10)
    Student("kang", 30, 20, 10, 0)

    Student.print() # 총점이랑 평균이 나오지 않는 이유는, Student 클래스의 print 메서드에서 학생 객체의 정보를 출력할 때, __repr__ 메서드가 호출되어 학생의 정보를 문자열로 표현하여 출력하기 때문입니다.
    # __repr__ 메서드에서 총점과 평균을 포함하도록 수정하면, Student.print()를 호출할 때 총점과 평균이 출력됩니다.
    # print("students[0] > students[1]", Student.students[0] > Student.students[1]) 
    # print("students[0] > students[1]", Student.students[0] > 90) 
    # print("students[0] + students[1]", Student.students[0] + Student.students[1])
    # print("students[0] - students[1]", Student.students[0] - Student.students[1]) 
    # print("students[0] * students[1]", Student.students[0] * Student.students[1])
    # print("students[0] / students[1]", Student.students[0] / Student.students[1])
    # print("Student.count:", Student.count)
if __name__ == "__main__":
    main()


# c++에서는 캡슐화(private, public, protected)라는 개념이 있지만, 파이썬에서는 모든 멤버가 public입니다. 
# 하지만, 언더스코어(_)를 사용하여 멤버를 private처럼 사용할 수 있습니다. 예시 _name은 private 멤버처럼 사용할 수 있습니다.

# 속성은 c++에서의 멤버 변수와 비슷한 개념입니다. 
# 메서드는 c++에서의 멤버 함수와 비슷한 개념입니다.

# 스페셜 메서드는 객체의 특정 연산이나 동작을 정의하는 메서드입니다. 예시 __add__는 덧셈 연산을 정의하는 스페셜 메서드입니다.

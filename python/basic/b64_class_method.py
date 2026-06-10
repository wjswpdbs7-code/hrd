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
    # print(students) # 학생 객체들의 리스트를 출력합니다. 이때 각 학생 객체는 메모리 주소로 표시됩니다. )
    # print(students[0])

    print("이름\t국어\t수학\t영어\t과학\t총점\t평균")
    for student in students:
        # print(student.to_string()+f"\t{student.get_sum()}\t{student.get_avg()}")
        print(student) # __repr__ 메서드가 정의되어 있기 때문에, print(student)는 student 객체의 __repr__ 메서드를 호출하여 학생의 정보를 문자열로 표현하여 출력합니다.

    # 클래스 함수 호출 하는법
    # Student.get_sum() # 이 방식은 클래스 함수를 호출하는 방식입니다. 하지만, 이 방식은 인스턴스 변수를 사용하지 않기 때문에, 일반적으로는 인스턴스를 생성하여 메서드를 호출하는 방식을 사용합니다.

if __name__ == "__main__":
    main()


# c++에서는 캡슐화(private, public, protected)라는 개념이 있지만, 파이썬에서는 모든 멤버가 public입니다. 
# 하지만, 언더스코어(_)를 사용하여 멤버를 private처럼 사용할 수 있습니다. 예시 _name은 private 멤버처럼 사용할 수 있습니다.

# 속성은 c++에서의 멤버 변수와 비슷한 개념입니다. 
# 메서드는 c++에서의 멤버 함수와 비슷한 개념입니다.
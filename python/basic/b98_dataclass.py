from dataclasses import dataclass # dataclass 데코레이터는 클래스 정의에 사용되어, 클래스의 인스턴스 변수에 대한 기본적인 메서드들을 자동으로 생성해주는 기능을 제공합니다.

@dataclass
class Student:
    name: str
    korean: int
    math: int
    english: int
    science: int

    def get_sum(self):
        return self.korean + self.math + self.english + self.science
    
    def get_avg(self):
        return self.get_sum() / 4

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

    print(students[0]) # dataclass 데코레이터를 사용하면, 클래스의 __repr__ 메서드가 자동으로 생성되어, 객체를 출력할 때 객체의 정보를 문자열로 표현하여 출력합니다. 따라서, print(students[0])는 Student(name='hong', korean=90, math=80, english=70, science=60)와 같은 형식으로 학생의 정보를 출력합니다.
    print(students[0].get_sum()) # 학생의 총점을 출력합니다. get_sum 메서드는 학생의 국어, 수학, 영어, 과학 점수를 모두 더하여 총점을 반환합니다. 따라서, print(students[0].get_sum())는 300을 출력합니다.
    print(students[0].get_avg()) # 학생의 평균을 출력합니다. get_avg 메서드는 학생의 총점을 4로 나누어 평균을 반환합니다. 따라서, print(students[0].get_avg())는 75.0을 출력합니다.

if __name__ == "__main__":
    main()
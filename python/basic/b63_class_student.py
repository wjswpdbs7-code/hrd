class Student:
    def __init__(self, name, korean, math, english, science):
        self.name = name
        self.korean = korean
        self.math = math
        self.english = english
        self.science = science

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

    print("이름\t국어\t수학\t영어\t과학")
    for student in students:
        print(f"{student.name}\t{student.korean}\t{student.math}\t{student.english}\t{student.science}")

if __name__ == "__main__":
    main()


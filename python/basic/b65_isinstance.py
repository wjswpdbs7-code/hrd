class Student:
    def study(self):
        print("studying")


class Teacher:
    def teach(self):
        print("teaching")

def main():
    student = Student()

    classroom = [Student(), Student(), Teacher(), Student(), Student()] #교실이라는 리스트에 학생 객체 4개 와 선생님 객체 1개가 있습니다.

    print(isinstance(student, Student)) # student 객체가 Student 클래스의 인스턴스인지 확인합니다. 결과는 True입니다.
    print(isinstance(student, int)) # student 객체가 int 클래스의 인스턴스인지 확인합니다. 결과는 False입니다.
    print(isinstance(student, object)) # student 객체가 object 클래스의 인스턴스인지 확인합니다. 결과는 True입니다. 
                                       # 모든 클래스는 object 클래스를 상속받기 때문에, student 객체는 object 클래스의 인스턴스입니다.
                                       
    print(isinstance(1, object)) # 1이 object 클래스의 인스턴스인지 확인합니다. 결과는 True입니다. 모든 객체는 object 클래스의 인스턴스이기 때문입니다.
    print(isinstance([1, 2, 3, student], object)) # [1, 2, 3, student]가 object 클래스의 인스턴스인지 확인합니다. 결과는 True입니다. 모든 객체는 object 클래스의 인스턴스이기 때문입니다.

    for person in classroom:
        if isinstance(person, Student): # person이 Student 클래스의 인스턴스인지 확인합니다. 
            person.study() # person이 Student 클래스의 인스턴스이면, study() 메서드를 호출하여 "studying"을 출력합니다.
        elif isinstance(person, Teacher): # person이 Teacher 클래스의 인스턴스인지 확인합니다. 
            person.teach() # person이 Teacher 클래스의 인스턴스이면, teach() 메서드를 호출하여 "teaching"을 출력합니다.


        # person.study() # person이 Student 클래스의 인스턴스이든 Teacher 클래스의 인스턴스이든 상관없이 study() 메서드를 호출하려고 시도합니다. 
        # Teacher 클래스에는 study() 메서드가 정의되어 있지 않기 때문에, Teacher 객체에 대해 study() 메서드를 호출하면 AttributeError가 발생합니다.
        # Attribute란 객체의 속성(예시 : person.name)이나 메서드를 말합니다. 예시 person.study()에서 study는 person 객체의 메서드입니다. 만약 person이 Teacher 클래스의 인스턴스라면, 
        # Teacher 클래스에는 study() 메서드가 정의되어 있지 않기 때문에 AttributeError가 발생합니다.

    

if __name__ == "__main__": 
    main()


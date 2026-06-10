class Person:
    def __init__(self, b):
        self.b = b
    def greet(self):
        print("안녕하세요.")

class University:
    def __init__(self, a):
        self.a = a
    def massage_credit(self):
        print("학점관리.")
    
class Undergraduate(Person, University):
    def __init__(self):
        Person.__init__(self, 1)
        University.__init__(self, 2)
    def study(self):
        print("공부하기.")
        
def main():
    james = Undergraduate()
    james.greet()
    james.massage_credit()
    james.study()
    print(james.a, james.b)
    print(Undergraduate.__mro__[0].__dict__) # __mro__는 클래스의 메서드 해석 순서를 나타내는 튜플입니다. Undergraduate 클래스의 __mro__는 (Undergraduate, Person, University, object)입니다. 이는 Undergraduate 클래스에서 메서드를 호출할 때, 먼저 Undergraduate 클래스에서 메서드를 찾고, 없으면 Person 클래스에서 찾고, 없으면 University 클래스에서 찾고, 마지막으로 object 클래스에서 찾는다는 것을 의미합니다.




if __name__ == "__main__":
    main()

# 이 코드는 다중 상속을 보여주는 예시입니다. Undergraduate 클래스는 Person 클래스와 University 클래스를 모두 상속받습니다.
#  Undergraduate 클래스의 인스턴스인 james는 greet() 메서드와 massage_credit() 메서드를 모두 사용할 수 있습니다. 또한, james는 study() 메서드도 사용할 수 있습니다. james.a와 james.b를 출력하면 각각 2와 1이 출력됩니다. 이는 Undergraduate 클래스의 __init__ 메서드에서 Person.__init__(self, 1)과 University.__init__(self, 2)를 호출하여 a와 b를 초기화했기 때문입니다. Undergraduate.__mro__[0].__dict__를 출력하면 Undergraduate 클래스의 네임스페이스가 출력됩니다.
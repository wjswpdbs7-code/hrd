class Test:
    def __init__(self, name):
        self.name = name
        print(f"{self.name} 이 생성되었습니다.")
    def __del__(self): # __del__ 메서드는 객체가 소멸될 때 호출되는 스페셜 메서드입니다. 
        print(f"{self.name} 이 소멸되었습니다.") 

    # def __new__(self): 
    # # __new__ 메서드는 객체가 생성될 때 호출되는 스페셜 메서드입니다. 
    # __new__ 메서드는 객체를 생성하는 역할을 하며, __init__ 메서드는 객체가 생성된 후에 초기화하는 역할을 합니다.
    # __new__ 메서드는 웬만하면 오버라이드하지 않는 것이 좋습니다. 
    # __new__ 메서드를 오버라이드할 때는, 반드시 super().__new__(cls)를 호출하여 객체를 생성해야 합니다.

def main():
    a = Test("a")
    b = Test("b")
    c = Test("c")
    print(a, b, c)
    del c # del 키워드는 객체를 명시적으로 소멸시키는 데 사용됩니다. del c는 변수 c에 할당된 객체를 소멸시키고, c 변수를 삭제합니다.

if __name__ == "__main__":
    main()
        
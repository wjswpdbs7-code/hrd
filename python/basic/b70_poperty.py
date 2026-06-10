import math

class Circle:
    def __init__(self, radius):
        self.__radius = radius

    # def get_radius(self):
    #     return self.__radius

    # Descriptor -> attr , getter, setter, deleter

    @property # @property 데코레이터는 radius 메서드를 속성으로 만들어줍니다. 이렇게 하면, radius 메서드를 인스턴스 변수처럼 사용할 수 있습니다.
    def radius(self):
        return self.__radius
    
    @radius.getter # @ 이건 radius 메서드가 getter 메서드임을 나타내는 데코레이터입니다. 이렇게 하면, radius 메서드를 호출할 때, getter 메서드가 호출되어 __radius 값을 반환합니다.
    def radius(self):
        print("getter")
        return self.__radius    
    
    @radius.setter# setter는 해당 속성에 값을 할당할 때 호출되는 메서드입니다. 
    def radius(self, value): 
        print("setter")
        self.__radius = value
        
    def get_area(self):
        return math.pi * (self.__radius ** 2)

def main():
    circle = Circle(10)
    # print(circle.get_radius()) # 이렇게 하면 get_radius 메서드를 호출하여 __radius 값을 반환합니다.
    # print(circle.radius) # 형태가 인스턴스 변수처럼 보이지만, 실제로는 radius 메서드가 호출되어 __radius 값을 반환합니다.
    # print(circle.radius) # getter
    circle.radius = 20 # setter
    circle.radius = 3.14
    circle.radius = -5
    print(circle.radius) # getter
    print(circle.get_area()) # get_area 메서드를 호출하여 원의 넓이를 반환합니다.


    #descriptor
    print(circle.__dict__) # circle 객체의 __dict__ 속성을 출력하여, 객체의 속성들을 확인할 수 있습니다. __dict__는 객체의 속성들을 딕셔너리 형태로 저장하는 특수한 속성입니다.
    print(vars(circle)) # Circle 클래스의 radius 속성에 대한 정보를 출력합니다. var() 함수는 객체의 속성에 대한 정보를 반환하는 내장 함수입니다. Circle.radius는 Circle 클래스의 radius 속성을 참조합니다.
    print(getattr(circle, "get_area")()) # getattr() 함수는 객체의 속성 값을 반환하는 내장 함수입니다. circle 객체에서 "get_area"라는 이름의 속성을 찾고, 해당 속성이 존재하면 그 값을 반환합니다. 만약 "get_area"라는 속성이 존재하지 않으면, None을 반환합니다.
    print(getattr(circle, "get_area2", None)) # getattr() 함수는 객체의 속성 값을 반환하는 내장 함수입니다. circle 객체에서 "get_area2"라는 이름의 속성을 찾고, 해당 속성이 존재하면 그 값을 반환합니다. 만약 "get_area2"라는 속성이 존재하지 않으면, None을 반환합니다.


    # _의 쓰임
    for _ in range(100): # 이 반복문에서는 반복할 구문에 변수가 필요하지 않기 때문에, _를 사용하여 반복 변수를 무시하고 있습니다. 이렇게 하면, 반복 변수에 대한 불필요한 이름을 피할 수 있습니다.
        print("loop", end=" ")
    a_tu = 1, 2, 3
    _, _, _, text = 1, 2, 3, "hello" # 언더스코어(_)는 변수 이름으로 사용될 때, 해당 변수가 중요하지 않거나 사용되지 않는다는 것을 나타내는 관례입니다. 예시 _, _, _, text = 1, 2, 3, "hello"에서 언더스코어(_)는 1, 2, 3 값을 무시하고, text 변수에 "hello" 값을 할당하는 데 사용됩니다. 이렇게 하면, 코드의 가독성을 높이고 불필요한 변수 이름을 피할 수 있습니다.
    print(text)

if __name__ == "__main__":
    main()
    


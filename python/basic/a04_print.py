class A:
    def __repr__(self): # __repr__는 객체의 문자열 표현을 정의하는 메서드입니다. 
        return "this is class A!!!-by CSK"
        # __repr__

# 오버라이딩 = 상속받은 메서드를 자식 클래스에서 재정의하는 것

def main():
    print(12345)
    print(1_234_567)
    print("jun je yun")
    print('python "class"') # 싱글 쿼트와 더블 쿼트는
    print(3.142592)

    print("this is", "python", "class") 
    print(10, 20, 30, "hi", "fifty")
    print()

    print("this is", "python", "class!!", sep="_", end="") 
    # sep는 구분자입니다. 구분자란 출력할 때 각 요소 사이에 넣는 문자열입니다. 
    # end는 출력이 끝난 후에 출력할 문자열입니다. 기본값은 줄바꿈 문자(\n)입니다. end=""로 설정하면 줄바꿈 없이 출력됩니다. 
    print("this is", "python", "class!!", sep="-")
    print(A())
    print(type(A()))


if __name__ == "__main__":
    main()

# 공백: 파이썬 프린트는 기본적으로 각 요소 다음에 공백을 넣어서 출력합니다. 예시 print("this is", "python", "class")는 this is python class를 출력합니다.

# C에서 싱글 쿼트와 더블 쿼트는 각각 문자와 문자열을 나타내는데 사용됩니다. 예시 'a'는 문자 a를 나타내고, "hello"는 문자열 hello를 나타냅니다.

# 하지만 파이썬에서는 싱글 쿼트와 더블 쿼트 모두 문자열을 나타내는 데 사용됩니다. 예시 'hello'와 "hello"는 모두 문자열 hello를 나타냅니다.

# 따라서, 파이썬에서는 싱글 쿼트와 더블 쿼트를 구분하지 않고, 둘 다 문자열을 나타내는 데 사용할 수 있습니다. 

#다만, 문자열 안에 싱글 쿼트나 더블 쿼트가 포함되어 있을 때, 문자열을 정의할 때 사용하는 쿼트와 다른 쿼트를 사용하면 편리합니다. 

# 예시 "python 'class'"는 문자열 python 'class'를 나타내고, 'python "class"'는 문자열 python "class"를 나타냅니다.
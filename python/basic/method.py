class Person:
    def __init__(self, name, age):
        self.age = age
    def __add__(self, other):
        if isinstance(other, Person):
            return Person(self.age + other.age)
        else:
            return NotImplemented

def main():
    kim = Person("Kim", 50)
    park = Person("Park", 40)
    kp = kim + park
    print(f"{kp.name}: {kp.age}")

if __name__ == "__main__":
    main()
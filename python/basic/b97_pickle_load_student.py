import random
from pathlib import Path
import pickle
from student_model import Student


def main():
    students = []
    path = Path(r"/home/korea_hrd_1_12/hrd/python/data/test.pickle")
    with open(path, "rb") as f:
        try:
            while data := pickle.load(f): # pickle.load()는 파일에서 객체를 읽어오는 함수입니다. 예시 data = pickle.load(f)는 파일 객체 f에서 객체를 읽어서 data 변수에 저장합니다. 
                students.append(data) # 읽어온 객체를 students 리스트에 추가합니다.
        except EOFError: # 파일의 끝에 도달하면, pickle.load()는 EOF
            pass
    for stu in students[0]:
        print(stu)
    Student.print(stu.math)

if __name__ == "__main__":
    main()

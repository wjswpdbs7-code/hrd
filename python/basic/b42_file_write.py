from pathlib import Path

def main():
    path = Path("/home/korea_hrd_1_12/hrd/python/data")
    # f = open(path + "/test.txt", "w") # "w"는 쓰기 모드로 파일을 엽니다. 파일이 존재하지 않으면 새로 생성되고, 존재하면 기존 파일이 덮어쓰기 됩니다.
    # f.write("hello python programming...!\n") # 파일에 문자열을 씁니다. 예시 f.write("hello python\n")는 파일에 "hello python"라는 문자열과 줄바꿈 문자를 씁니다.
    # f.close() # 파일을 닫습니다. 파일을 닫지 않으면, 파일에 대한 변경 사항이 저장되지 않을 수 있습니다. 예시 f.close()는 파일을 닫습니다.
    with open(path / "test.txt", "a", encoding="utf-8") as f: # with 문을 사용하여 파일을 열고 닫습니다. with 문은 블록이 끝나면 자동으로 파일을 닫아줍니다. 예시 with open("test.txt", "w") as f: f.write("hello python\n")는 파일을 열고, 문자열을 쓰고, 파일을 닫는 과정을 자동으로 처리합니다. with 문을 사용하면, 파일을 열고 닫는 것을 잊어버릴 위험이 줄어듭니다.
        f.write("hello!!!!!!!!!!!!! python programming...!\n")

# 다만 이렇게 파일 객체를 만들어 사용하는것은 권장되지 않습니다. 

# 왜냐하면, 파일 객체를 만들고 나서, 파일을 닫지 않으면, 파일에 대한 변경 사항이 저장되지 않을 수 있기 때문입니다. 

# 예시 f = open("test.txt", "w")로 파일 객체를 만들고, f.write("hello python\n")로 파일에 문자열을 쓴 후
 
# f.close()로 파일을 닫지 않으면, 파일에 "hello python"라는 문자열이 저장되지 않을 수 있습니다.


# context manager를 사용하여 파일을 열고 닫는 것이 좋습니다.

# with open(path / "test.txt", "w") as f: # with 문을 사용하여 파일을 열고 닫습니다. with 문은 블록이 끝나면 자동으로 파일을 닫아줍니다. 

# 예시 with open("test.txt", "w") as f: f.write("hello python\n")는 파일을 열고, 문자열을 쓰고, 파일을 닫는 과정을 자동으로 처리합니다. 

# with 문을 사용하면, 파일을 열고 닫는 것을 잊어버릴 위험이 줄어듭니다.

if __name__ == "__main__":
    main()


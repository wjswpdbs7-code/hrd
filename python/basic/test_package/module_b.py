module_var_b = "b 모듈의 변수이다!"


def module_b_func():
    print("b 모듈의 함수")


class Module_b:
    def __repr__(self) -> str:
        return "b 모듈의 클래스이다."
    

    # hellow from module b라고 출력 되는데 b 모듈의 변수이다! 가 나와야 하는데 왜 hellow from module b가 나오는가?
    # init 파일에서 module_var_b를 import 했기 때문에 module_var_b의 값이 b 모듈의 변수이다!로 설정되어 있기 때문입니다. init 파일에서 module_var_b를 import 하지 않았다면, module_var_b의 값은 hellow from module b로 설정
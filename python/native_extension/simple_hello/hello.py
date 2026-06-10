try:
    from . import _hello_core
except ImportError:
    class _FallbackCore:
        @staticmethod
        def make_greeting(name: str) -> str:
            return f"hello, {name}!"

        @staticmethod
        def print_hello() -> None:
            print("Hello from a small C extension!")

    _hello_core = _FallbackCore()


class Hello:
    def __init__(self, name: str) -> None:
        self.name = name

    def greet(self) -> str:
        return _hello_core.make_greeting(self.name)


def print_hello() -> None:
    _hello_core.print_hello()
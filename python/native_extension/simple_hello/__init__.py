from . import hello as _hello

Hello = _hello.Hello
print_hello = _hello.print_hello

__all__ = ["Hello", "print_hello"]

del _hello
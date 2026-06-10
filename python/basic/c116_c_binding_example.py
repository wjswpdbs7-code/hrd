from pathlib import Path
import sys

package_root = Path(__file__).resolve().parents[1] / "native_extension"
if str(package_root) not in sys.path:
    sys.path.insert(0, str(package_root))

import simple_hello


def main():
    simple_hello.print_hello()
    a = simple_hello.Hello("choi")
    print(a.name)
    print(a.greet())


if __name__ == "__main__":
    main()
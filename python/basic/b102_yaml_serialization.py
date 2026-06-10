import yaml
from pathlib import Path

def main():
    path = Path(r"/home/korea_hrd_1_12/hrd/python/data/test.yaml")

    with path.open("r", encoding="utf-8") as f:
        data = yaml.load(f)
        print(data)
        print(type(data))
        print(data["abc"])
        print(data["subject"]["korean"])

if __name__ == "__main__":
    main()




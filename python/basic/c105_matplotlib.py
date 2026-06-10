# pip install matplotlib
# pip install pandas
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

def main():
    csv_path = Path(r"/home/korea_hrd_1_12/hrd/python/data")
    df = pd.read_csv(csv_path / "ta_20260527093812.csv")
    df.info()
    # plt.figure(figsize=(12, 6))
    plt.plot(df["timestamp"], df["average"])
    plt.show()

if __name__ == "__main__":
    main()



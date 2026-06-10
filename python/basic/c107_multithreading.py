import threading
import time

total = 0

def task(name, duration):
    global total
    print(f"쓰레드 {name} 시작")
    for i in range(1_000_000):
        total += 1
    time.sleep(duration)
    print(f"쓰레드 {name} {duration}초 후 종료")

def main():
    # task("first", 5)
    # task("second", 5)
    threads=[]
    for i in range(4):
        t = threading.Thread(target=task, args=(f"T{i+1}", 5 + 1))
        threads.append(t)
        t.start() # 실제 함수가 실행되는 시점

    for t in threads:
        t.join() # 쓰레드가 종료될 때까지 기다리는 메소드
    print("메인은 언제 실행될까요?")
    

if __name__ == "__main__":
    main()
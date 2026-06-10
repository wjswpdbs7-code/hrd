import asyncio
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

async def hello():
    print("hello   함수 시작")
    await asyncio.sleep(5) # 5초 동안 대기하는 비동기 함수
    print("hello   함수 끝")

async def main():
    print("main   함수 시작")
    t1 = asyncio.create_task(hello())
    t2 = asyncio.create_task(hello())
    t3 = asyncio.create_task(hello())

    await t1
    await t2
    await t3
    print("main   함수 끝")

if __name__ == "__main__":
    asyncio.run(main())
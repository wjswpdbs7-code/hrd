import requests

url = "https://naver.com"
response = requests.get(url)

print("start", response.status_code)
print("text", response.text)

# 네이버의 HTML이 출력됨
프로젝트: Supabase를 이용한 이미지 업로드 및 열람 (Flask)

설명:
- 회원 가입/로그인 기능
- 회원이 이미지를 업로드하면 Supabase REST API를 통해 Postgres 테이블에 이미지(Base64)와 메타데이터를 저장
- 갤러리 페이지에서 업로드된 이미지들을 열람

준비
1) Supabase 프로젝트의 SQL 에디터에 아래 마이그레이션 파일 내용을 실행하여 테이블을 생성하세요: [migrations/create_tables.sql](migrations/create_tables.sql)
2) 환경 변수 설정: `.env` 파일을 생성하고 아래 값을 채우세요 (예시는 `.env.example` 참조)

환경 변수
- `SUPABASE_URL` 예: https://vnytvsqkwowoydzgtptt.supabase.co
- `SUPABASE_KEY` 예: sb_publishable_edBmUQPym8QijT9XHD_iNA_9qo235ca
- `FLASK_SECRET` 임의의 비밀 문자열

실행
```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
export FLASK_APP=app.py
export FLASK_ENV=development
# 또는 .env 파일 사용
flask run
```

사용법
- `/register` 회원가입
- `/login` 로그인
- `/upload` 이미지 업로드
- `/gallery` 모든 이미지 열람

보안/제약
- 이 예제는 간단한 데모용입니다. 퍼블리셔블 키를 사용하므로 권한/보안에 주의하세요.

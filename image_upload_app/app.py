import os
import base64
from flask import Flask, render_template, request, redirect, url_for, session, flash
import requests
from werkzeug.security import generate_password_hash, check_password_hash
from dotenv import load_dotenv

load_dotenv()

SUPABASE_URL = os.getenv('SUPABASE_URL')
SUPABASE_KEY = os.getenv('SUPABASE_KEY')
FLASK_SECRET = os.getenv('FLASK_SECRET', 'dev-secret')

if not SUPABASE_URL or not SUPABASE_KEY:
    raise RuntimeError('SUPABASE_URL and SUPABASE_KEY must be set in environment')

REST_BASE = SUPABASE_URL.rstrip('/') + '/rest/v1'
HEADERS = {
    'apikey': SUPABASE_KEY,
    'Authorization': f'Bearer {SUPABASE_KEY}',
    'Content-Type': 'application/json',
}

app = Flask(__name__)
app.secret_key = FLASK_SECRET


def supabase_insert(table, row):
    url = f"{REST_BASE}/{table}"
    r = requests.post(url, json=row, headers=HEADERS)
    r.raise_for_status()
    return r.json()


def supabase_select(table, params=None):
    url = f"{REST_BASE}/{table}"
    r = requests.get(url, headers=HEADERS, params=params)
    r.raise_for_status()
    return r.json()


@app.route('/')
def index():
    return redirect(url_for('gallery'))


@app.route('/register', methods=['GET', 'POST'])
def register():
    if request.method == 'POST': # 만약 POST 요청이라면 폼에서 이메일과 패스워드를 받아서 회원가입 처리
        email = request.form['email'] # 폼에서 이메일을 받아옴
        password = request.form['password'] # 폼에서 패스워드를 받아옴
        pw_hash = generate_password_hash(password) # 패스워드를 해시화하여 저장 (보안상 이유로 원본 패스워드는 저장하지 않음)
        try:
            supabase_insert('members', {'email': email, 'password': pw_hash})
            flash('회원가입 성공. 로그인 해주세요.', 'success')
            return redirect(url_for('login'))
        except Exception as e:
            flash('가입 실패: ' + str(e), 'danger')
    return render_template('register.html')


@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        email = request.form['email']
        password = request.form['password']
        try:
            users = supabase_select('members', params={'email': f'eq.{email}', 'select': '*'} )
            if not users:
                flash('존재하지 않는 사용자입니다.', 'danger')
            else:
                user = users[0]
                if check_password_hash(user['password'], password):
                    session['user'] = {'id': user['id'], 'email': user['email']}
                    flash('로그인 성공', 'success')
                    return redirect(url_for('gallery'))
                else:
                    flash('비밀번호 불일치', 'danger')
        except Exception as e:
            flash('로그인 오류: ' + str(e), 'danger')
    return render_template('login.html')


@app.route('/logout')
def logout():
    session.pop('user', None)
    return redirect(url_for('login'))


@app.route('/upload', methods=['GET', 'POST'])
def upload():
    if 'user' not in session:
        return redirect(url_for('login'))
    if request.method == 'POST':
        f = request.files.get('image')
        if not f:
            flash('이미지 파일을 선택하세요.', 'warning')
            return redirect(request.url)
        data = base64.b64encode(f.read()).decode('ascii')
        mimetype = f.mimetype or 'application/octet-stream'
        filename = f.filename
        row = {
            'member_id': session['user']['id'],
            'filename': filename,
            'data': data,
            'mime': mimetype,
        }
        try:
            supabase_insert('images', row)
            flash('업로드 성공', 'success')
            return redirect(url_for('gallery'))
        except Exception as e:
            flash('업로드 실패: ' + str(e), 'danger')
    return render_template('upload.html')


@app.route('/gallery')
def gallery():
    imgs = []
    try:
        rows = supabase_select('images', params={'select': 'id,member_id,filename,data,mime,created_at', 'order': 'created_at.desc'})
        for r in rows:
            data_url = f"data:{r.get('mime','image/jpeg')};base64,{r.get('data','')}"
            imgs.append({'id': r['id'], 'filename': r.get('filename'), 'data_url': data_url, 'member_id': r.get('member_id')})
    except Exception as e:
        flash('이미지 로드 오류: ' + str(e), 'danger')
    return render_template('gallery.html', images=imgs)


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)

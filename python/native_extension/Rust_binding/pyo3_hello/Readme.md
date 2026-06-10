# Rust Binding: PyO3 Hello

Rust로 Python extension module을 만드는 예제입니다. 빌드 결과는 Python에서 `import rust_hello`로 가져올 수 있는 `.pyd/.so` 바이너리입니다.

## 구조

```text
pyo3_hello/
  Cargo.toml
  pyproject.toml
  src/lib.rs
  rust_hello.pyi
  py.typed
  use_rust_hello.py
```

## 빌드 준비

```powershell
pip install maturin
```

Rust toolchain은 `rustup`으로 설치되어 있어야 합니다. 
확인 방법은 `rustc --version`입니다.

Command 'rustc' not found, but can be installed with:
sudo snap install rustup  # version 1.28.2, or
sudo apt  install rustc   # version 1.75.0+dfsg0ubuntu1~bpo0-0ubuntu0.22.04.1
See 'snap info rustup' for additional versions.
이경우 `sudo apt install rustc`로 설치하면 됩니다.

## 빌드

```powershell
maturin develop -- -i /usr/bin/python3
```
💥 maturin failed
  Caused by: Couldn't find a virtualenv or conda environment, but you need one to use this command. For maturin to find your virtualenv you need to either set VIRTUAL_ENV (through activate), set CONDA_PREFIX (through conda activate) or have a virtualenv called .venv in the current or any parent folder. See https://virtualenv.pypa.io/en/latest/index.html on how to use virtualenv or use `maturin build` and `pip install <path/to/wheel>` instead.
  해석 : `maturin develop` 명령은 가상환경이 필요하지만 찾을 수 없다는 에러입니다. 가상환경을 활성화하거나, `maturin build`로 빌드한 후 `pip install <path/to/wheel>`로 설치할 수 있습니다.
 가상환경을 활성화 하려면 ```powershell
python -m venv .venv
.\.venv\Scripts\activate
```
💥 maturin failed
  Caused by: pyproject.toml at /home/korea_hrd_1_12/hrd/python/native_extension/Rust_binding/pyo3_hello/pyproject.toml is invalid
  Caused by: TOML parse error at line 1, column 1
  |
1 | 
  | ^
missing field `build-system`
  해석 : `pyproject.toml` 파일이 유효하지 않다는 에러입니다. `build-system` 필드가 누락되었습니다. `pyproject.toml` 파일에 다음 내용을 추가해야 합니다.

```toml
[build-system]
requires = ["maturin>=0.13,<0.14"]
build-backend = "maturin"
```

korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/native_extension/Rust_binding/pyo3_hello$ maturin develop -- -i /usr/bin/python3
⚠️  Warning: You specified maturin>=0.13,<0.14 in pyproject.toml under `build-system.requires`, but the current maturin version is 1.13.3
💥 maturin failed
  Caused by: Cargo metadata failed. Do you have cargo in your PATH?
  Caused by: No such file or directory (os error 2)
  해석 : `cargo` 명령이 PATH에 없다는 에러입니다. Rust toolchain이 제대로 설치되어 있는지 확인해야 합니다. `rustc --version` 명령으로 Rust가 설치되어 있는지 확인할 수 있습니다. 만약 설치되어 있지 않다면, `rustup`을 사용하여 Rust를 설치해야 합니다.

  korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/native_extension/Rust_binding/pyo3_hello$ sudo snap install rustup
[sudo] password for korea_hrd_1_12: 
error: This revision of snap "rustup" was published using classic confinement and thus may perform
       arbitrary system changes outside of the security sandbox that snaps are usually confined to,
       which may put your system at risk.

       If you understand and want to proceed repeat the command including --classic.
해석 : `rustup` snap이 classic confinement으로 게시되어 있어 시스템에 잠재적인 위험이 있을 수 있다는 경고입니다. `rustup`을 설치하려면 `--classic` 옵션을 추가하여 명령을 다시 실행해야 합니다.
```powershell
sudo snap install rustup --classic
```
korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/native_extension/Rust_binding/pyo3_hello$ sudo snap install rustup --classic
2026-05-27T17:11:15+09:00 INFO Waiting for automatic snapd restart...
2026-05-27T17:11:16+09:00 INFO Waiting for automatic snapd restart...
2026-05-27T17:11:17+09:00 INFO Waiting for automatic snapd restart...
2026-05-27T17:11:18+09:00 INFO Waiting for automatic snapd restart...
rustup 1.28.2 from Canonical✓ installed
해석 : `rustup`이 성공적으로 설치되었습니다. 이제 `rustc --version` 명령을 실행하여 Rust가 제대로 설치되었는지 확인할 수 있습니다.

```powershell
rustc --version
```
rustc 1.28.2 (aa3ca1994 2018-07-18)
해석 : Rust 컴파일러가 성공적으로 설치되었고, 버전 1.28.2가 사용 중입니다. 이제 `maturin develop` 명령을 다시 실행하여 Rust korea_hrd_1_12@DESKTOP-9EFVOSO:~/hrd/python/native_extension/Rust_binding/pyo3_hello$ maturin develop
⚠️  Warning: You specified maturin>=0.13,<0.14 in pyproject.toml under `build-system.requires`, but the current maturin version is 1.13.3
error: failed to parse manifest at `/home/korea_hrd_1_12/hrd/python/native_extension/Rust_binding/pyo3_hello/Cargo.toml`

Caused by:
  can't find library `rust_hello`, rename file to `src/lib.rs` or specify lib.path
💥 maturin failed
  Caused by: Cargo metadata failed. Does your crate compile with `cargo build`?
  Caused by: `cargo metadata` exited with an error: 

  해석 : `Cargo.toml` 파일에서 `rust_hello` 라이브러리를 찾을 수 없다는 에러입니다. Rust 소스 파일이 `src/lib.rs`에 있어야 합니다. `Cargo.toml` 파일의 `[lib]` 섹션에서 `name` 필드가 `rust_hello`로 설정되어 있는지 확인해야 합니다.

  [package]
name = "rust_hello"
version = "0.1.0"
edition = "2021"

[lib]
name = "rust_hello"
crate-type = ["cdylib"]

[dependencies]
pyo3 = { version = "0.22", features = ["extension-module"] }

toml 파일 현재 내용입니다. `name` 필드가 `rust_hello`로 설정되어 있고, `crate-type`이 `cdylib`로 설정되어 있는지 확인해야 합니다. `src/lib.rs` 파일이 존재하는지 확인해야 합니다. `src/lib.rs` 파일이 존재하지 않거나, `Cargo.toml` 파일의 `[lib]` 섹션이 올바르게 설정되어 있지 않으면 이 에러가 발생할 수 있습니다. `

  ```toml

## 실행


```powershell
python use_rust_hello.py
```

## 수업 포인트

- `#[pyfunction]`은 Rust 함수를 Python 함수로 노출합니다.
- `#[pymodule]`은 Python에서 import할 module을 만듭니다.
- `.pyi`는 Rust 바이너리 module을 Python 타입 관점에서 설명합니다.  
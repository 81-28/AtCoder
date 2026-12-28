import sys
import re
import time
import shutil
import hashlib
import subprocess
import fcntl
from pathlib import Path


ROOT = Path(__file__).resolve().parent
CACHE = Path.home() / ".cache/atcoder/samples"
TTL = 7 * 24 * 60 * 60
OJ = Path.home() / ".local/bin/oj"


def run(*args, **kwargs):
    return subprocess.run(args, **kwargs).returncode == 0


def status(text, color):
    print(f"\n\033[1;97;{color}m{text:^50}\033[0m\n")


def cleanup():
    CACHE.mkdir(parents=True, exist_ok=True)

    for path in CACHE.iterdir():
        if not path.is_dir():
            continue

        if time.time() - path.stat().st_mtime <= TTL:
            continue

        with path.with_suffix(".lock").open("a") as lock:
            try:
                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError:
                continue

            if path.exists() and time.time() - path.stat().st_mtime > TTL:
                shutil.rmtree(path)


def download(url, path):
    if not (path / ".complete").exists():
        if path.exists():
            shutil.rmtree(path)

        if not run(str(OJ), "d", "-d", str(path), url):
            return False

        if not list(path.glob("*.in")):
            return False

        (path / ".complete").touch()

    path.touch()
    return True


def copy_source(source):
    return run(
        "clip.exe",
        input=source.read_text(encoding="utf-8").encode("utf-16le")
    )


def main():
    mode = sys.argv[1]
    source = Path(sys.argv[2]).resolve()
    exe = source.parent / "a.out"

    # 自作ケースで実行
    if mode == "custom":
        with (ROOT / "in.txt").open() as f:
            return subprocess.run(
                [str(exe)],
                stdin=f,
                cwd=source.parent
            ).returncode

    # テストを省略してコピー
    if mode == "force":
        if not copy_source(source):
            status("COPY FAILED", 41)
            return 1

        status("COPIED WITHOUT TEST", 43)
        return 0

    # ソースコードの先頭から問題URLを取得
    text = source.read_text(encoding="utf-8")
    match = re.match(r"//\s*(https?://\S+)", text)

    if not match:
        status("PROBLEM URL NOT FOUND", 41)
        return 1

    url = match[1]

    # サンプル取得・テスト
    if mode in ("download", "test", "submit"):
        cleanup()

        key = hashlib.sha256(url.encode()).hexdigest()[:16]
        path = CACHE / key

        # バックグラウンド取得との競合を防止
        with path.with_suffix(".lock").open("a") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)

            if not download(url, path):
                status("DOWNLOAD FAILED", 41)
                return 1

            if mode == "download":
                return 0

            if not run(
                str(OJ), "t",
                "-d", str(path),
                "-c", "./a.out",
                cwd=source.parent
            ):
                status("TEST FAILED", 41)
                return 1

    # 全サンプル成功時にコピー
    if mode == "submit":
        if not copy_source(source):
            status("COPY FAILED", 41)
            return 1

        status("READY TO SUBMIT", 42)
        return 0

    if mode == "test":
        status("ALL SAMPLES PASSED", 42)
        return 0

    return 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError) as e:
        print(e)
        status("ERROR", 41)
        sys.exit(1)

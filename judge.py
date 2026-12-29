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
LOCK = CACHE.parent / "samples.lock"
TTL = 24 * 60 * 60
OJ = Path.home() / ".local/bin/oj"

GREEN = 42
RED = 41
YELLOW = 43

ANSI = re.compile(r"\x1b\[[0-?]*[ -/]*[@-~]")


def run(*args, **kwargs):
    return subprocess.run(args, **kwargs).returncode == 0


def status(text, color):
    print(f"\n\033[1;97;{color}m{text:^50}\033[0m\n")


def cleanup():
    CACHE.mkdir(parents=True, exist_ok=True)

    for path in CACHE.iterdir():
        if path.is_dir():
            if time.time() - path.stat().st_mtime >= TTL:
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


def test_samples(path, cwd):
    total = len(list(path.glob("*.in")))
    passed = 0
    errors = set()

    with subprocess.Popen(
        [
            str(OJ), "t",
            "-d", str(path),
            "-c", "./a.out"
        ],
        cwd=cwd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        encoding="utf-8",
        errors="replace",
        bufsize=1
    ) as proc:
        for line in proc.stdout:
            print(line, end="", flush=True)
            text = ANSI.sub("", line).strip()

            if re.match(r"\[SUCCESS\]\s+AC\b", text):
                passed += 1

            elif re.match(r"\[(FAILURE|ERROR)\]", text):
                if re.search(
                    r"\bTLE\b|time limit exceeded",
                    text, re.I
                ):
                    errors.add("TLE")

                elif re.search(
                    r"\bRE\b|runtime error|return code|exit code",
                    text, re.I
                ):
                    errors.add("RE")

                elif re.search(
                    r"\bMLE\b|memory limit exceeded",
                    text, re.I
                ):
                    errors.add("MLE")

                elif re.search(
                    r"\bWA\b|wrong answer",
                    text, re.I
                ):
                    errors.add("WA")

        success = proc.wait() == 0

    result = f"{passed}/{total} PASSED"

    if not success or passed != total or total == 0:
        verdict = " / ".join(
            e for e in ("WA", "TLE", "RE", "MLE")
            if e in errors
        )

        status(f"{verdict or 'TEST FAILED'} — {result}", RED)
        return False, result

    return True, result


def judge(mode, source):
    source = Path(source).resolve()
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
            status("COPY FAILED", RED)
            return 1

        status("COPIED WITHOUT TEST", YELLOW)
        return 0

    # 問題URLを取得
    text = source.read_text(encoding="utf-8")
    match = re.match(r"//\s*(https?://\S+)", text)

    if not match:
        status("PROBLEM URL NOT FOUND", RED)
        return 1

    url = match[1]

    if mode not in ("download", "test", "submit"):
        return 1

    CACHE.mkdir(parents=True, exist_ok=True)

    key = hashlib.sha256(url.encode()).hexdigest()[:16]
    path = CACHE / key

    # キャッシュ全体の排他制御
    with LOCK.open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)

        cleanup()

        if not download(url, path):
            status("DOWNLOAD FAILED", RED)
            return 1

        if mode == "download":
            return 0

        success, result = test_samples(path, source.parent)

        if not success:
            return 1

    # 全サンプル成功時にコピー
    if mode == "submit":
        if not copy_source(source):
            status("COPY FAILED", RED)
            return 1

        status(f"READY TO SUBMIT — {result}", GREEN)
        return 0

    if mode == "test":
        status(f"AC — {result}", GREEN)
        return 0

    return 1


def main():
    mode = sys.argv[1]
    result = 0

    # 一括取得にも対応
    for source in sys.argv[2:]:
        try:
            result |= judge(mode, source)
        except (OSError, ValueError) as e:
            print(e)
            status("ERROR", RED)
            result = 1

    return result


if __name__ == "__main__":
    sys.exit(main())

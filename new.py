import sys
import re
import json
import time
import hashlib
import subprocess
from pathlib import Path
from urllib.request import urlopen
from urllib.parse import urlparse
from string import ascii_lowercase


ROOT = Path(__file__).resolve().parent / "template"
TEMPLATE = ROOT / "temp.cpp"
CACHE = ROOT / ".problems.json"
HISTORY = ROOT / ".new_history.json"

ATCODER = "https://atcoder.jp/contests"
API = "https://kenkoooo.com/atcoder/resources/contest-problem.json"

HELP = """Usage:
  new abc123_d       Create a problem file
  new abc123         Create all contest files
  new abc123 4       Create 4 contest files
  new tessoku_book_a Create a problem file
  new tessoku-book   Create all contest files
  new test           Create a file without URL
  new test URL       Create a file with URL
  new URL            Create a file from URL
  new undo           Undo the last creation
  new help           Show this help
  new                Interactive input
"""

REMOVE = r"(?ms)^[ \t]*// BEGIN[ \t]*\n.*?^[ \t]*// END[ \t]*\n?"
CURSOR = r"(?m)// CURSOR[ \t]*$"


def fetch(url):
    with urlopen(url, timeout=10) as res:
        return res.read().decode("utf-8")


def load_template():
    return re.sub(
        REMOVE, "", TEMPLATE.read_text(encoding="utf-8")
    )


def load_problems():
    data = json.loads(CACHE.read_text(encoding="utf-8")) if CACHE.exists() else []

    if not CACHE.exists() or time.time() - CACHE.stat().st_mtime > 3600:
        try:
            data = json.loads(fetch(API))
            CACHE.write_text(json.dumps(data), encoding="utf-8")
        except Exception as e:
            print(f"Cache update failed: {e}")

    return data


def task(contest, problem):
    return problem, f"{ATCODER}/{contest}/tasks/{problem}"


def predict(contest, labels):
    return [
        task(contest, f"{contest}_{c.lower()}")
        for c in labels
    ]


def contest_tasks(contest):
    # 公開済みの問題一覧を取得
    try:
        html = fetch(f"{ATCODER}/{contest}/tasks")
        ids = re.findall(
            rf'href="/contests/{re.escape(contest)}/tasks/([^"/]+)"',
            html
        )
        if ids:
            return [task(contest, p) for p in dict.fromkeys(ids)]
    except Exception:
        pass

    # コンテスト開始前は配点表から問題を推定
    try:
        html = fetch(f"{ATCODER}/{contest}")
    except Exception:
        return []

    for table in re.findall(r"<table\b.*?</table>", html, re.S):
        if "配点" not in table and "Score" not in table:
            continue

        labels = re.findall(
            r"<t[dh][^>]*>\s*([A-Z])\s*</t[dh]>",
            table
        )

        if labels:
            return predict(contest, dict.fromkeys(labels))

    # 問題数を取得できなかった場合
    count = input("Problem count (Enter to cancel): ").strip()
    return predict(contest, ascii_lowercase[:parse_count(count)]) if count else []


def is_url(s):
    return urlparse(s).scheme in ("http", "https")


def url_name(url):
    u = urlparse(url)
    parts = u.path.strip("/").split("/")

    if u.hostname == "codeforces.com" and len(parts) >= 4:
        if parts[0] == "contest" and parts[2] == "problem":
            return f"cf{parts[1]}_{parts[3].lower()}"

    return parts[-1] or u.hostname


def parse_count(s):
    n = int(s)
    if not 1 <= n <= 26:
        raise ValueError("Problem count must be 1-26")
    return n


def resolve(args):
    name = args[0]

    # ファイル名 + URL、またはコンテストID + 問題数
    if len(args) == 2:
        if is_url(args[1]):
            return [(name, args[1])]
        return predict(name, ascii_lowercase[:parse_count(args[1])])

    # URLから生成
    if is_url(name):
        return [(url_name(name), name)]

    # AtCoder Problemsのデータから検索
    data = json.loads(CACHE.read_text(encoding="utf-8")) if CACHE.exists() else []

    def search(data):
        return list(dict.fromkeys(
            task(p["contest_id"], p["problem_id"])
            for p in data
            if name in (p["contest_id"], p["problem_id"])
        ))

    tasks = search(data) or search(load_problems())

    if tasks:
        if all(p == name for p, _ in tasks):
            return tasks[:1]
        return tasks

    # AtCoderのコンテストページから取得
    tasks = contest_tasks(name)
    if tasks:
        return tasks

    # 通常のファイルとして生成
    if input(f"Create {name}.cpp without URL? [y/N]: ").lower() == "y":
        return [(name, "")]

    return []


def digest(code):
    # カーソルマーカーの削除はファイルの変更とみなさない
    code = re.sub(CURSOR, "", code)
    return hashlib.sha256(code.encode("utf-8")).hexdigest()


def prefetch(paths):
    subprocess.Popen(
        [
            sys.executable,
            str(ROOT.parent / "judge.py"),
            "download",
            *paths
        ],
        stdin=subprocess.DEVNULL,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        start_new_session=True
    )


def create(tasks, contest=None):
    if not tasks:
        return

    code = load_template()
    history = []
    created_dir = None
    directory = Path.cwd()

    if contest:
        if not re.fullmatch(r"[\w.-]+", contest) or contest in (".", ".."):
            raise ValueError("Invalid contest ID")

        if directory.name != contest:
            directory = directory / contest

            if not directory.exists():
                directory.mkdir()
                created_dir = str(directory)

    for name, url in tasks:
        name = name.removesuffix(".cpp")

        if not re.fullmatch(r"[\w.-]+", name) or name in (".", ".."):
            print(f"Invalid name: {name}")
            continue

        path = (directory / f"{name}.cpp").resolve()
        text = f"// {url}\n\n{code}" if url else code

        try:
            with path.open("x", encoding="utf-8") as f:
                f.write(text)
        except FileExistsError:
            print(f"Skipped: {path.name}")
            continue

        history.append({
            "path": str(path),
            "hash": digest(text),
            "url": url
        })

        print(f"Created: {path.relative_to(Path.cwd())}")

    if history:
        HISTORY.write_text(
            json.dumps({
                "files": history,
                "directory": created_dir
            }, indent=2),
            encoding="utf-8"
        )

        paths = [item["path"] for item in history if item["url"]]

        if paths:
            prefetch(paths)

    elif created_dir:
        directory.rmdir()

    print(f"{len(history)} created.")


def undo():
    if not HISTORY.exists():
        print("No history.")
        return

    targets = []

    history = json.loads(HISTORY.read_text(encoding="utf-8"))
    directory = None

    if isinstance(history, dict):
        directory = history.get("directory")
        history = history["files"]

    for item in history:
        path = Path(item["path"])

        if not path.exists():
            continue

        # 編集済みのファイルは削除しない
        if digest(path.read_text(encoding="utf-8")) != item["hash"]:
            print(f"Keep (modified): {path.name}")
            continue

        targets.append(path)
        print(f"Delete: {path}")

    if targets and input("Delete these files? [y/N]: ").lower() == "y":
        for path in targets:
            path.unlink()

        if directory:
            try:
                Path(directory).rmdir()
                print(f"Removed directory: {directory}")
            except OSError:
                pass

        HISTORY.unlink()
        print(f"{len(targets)} deleted.")


def main():
    args = sys.argv[1:] or input("ID: ").split()

    if not args or args[0] in ("help", "-h", "--help"):
        print(HELP)
    elif args == ["undo"]:
        undo()
    elif len(args) <= 2:
        tasks = resolve(args)
        contest = None

        if len(args) == 2 and not is_url(args[1]):
            contest = args[0]
        elif len(args) == 1 and not is_url(args[0]):
            if tasks and all(
                url.startswith(f"{ATCODER}/{args[0]}/tasks/")
                for _, url in tasks
            ):
                contest = args[0]

        create(tasks, contest)
    else:
        print(HELP)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as e:
        print(f"Error: {e}")

import sys
import re
import hashlib
import subprocess
import fcntl
from pathlib import Path


GXX = "/usr/bin/g++"
ACL = Path.home() / "_ac/ac-library"
CACHE = Path.home() / ".cache/atcoder/pch"

FLAGS = [
    "-std=gnu++23",
    "-O2",
    "-DONLINE_JUDGE",
    "-fdiagnostics-color=always",
    "-g",
    f"-I{ACL}"
]


def run(args):
    return subprocess.run(args).returncode


def main():
    source = Path(sys.argv[1]).resolve()
    exe = source.parent / "a.out"

    text = source.read_text(encoding="utf-8")

    use_acl = bool(re.search(
        r"^\s*#\s*include\s*[<\"]atcoder/all[>\"]",
        text,
        re.M
    ))

    CACHE.mkdir(parents=True, exist_ok=True)

    header = CACHE / ("acl.hpp" if use_acl else "std.hpp")
    pch = header.with_suffix(".hpp.gch")
    stamp = header.with_suffix(".stamp")

    content = "#include <bits/stdc++.h>\n"

    if use_acl:
        content += "#include <atcoder/all>\n"

    version = subprocess.check_output([GXX, "--version"])

    # コンパイラやオプションの変更を検出
    key = hashlib.sha256()
    key.update(version)
    key.update(repr(FLAGS).encode())
    key.update(content.encode())

    # ACLの更新を検出
    if use_acl:
        for path in sorted((ACL / "atcoder").rglob("*")):
            if path.is_file():
                key.update(str(path).encode())
                key.update(path.read_bytes())

    signature = key.hexdigest()

    with (CACHE / "build.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)

        # 初回または設定変更時だけPCHを生成
        if (
            not pch.exists()
            or not header.exists()
            or not stamp.exists()
            or stamp.read_text() != signature
        ):
            print("Generating PCH...", flush=True)

            stamp.unlink(missing_ok=True)
            header.write_text(content)

            result = run([
                GXX,
                *FLAGS,
                "-x", "c++-header",
                str(header),
                "-o", str(pch)
            ])

            if result != 0:
                pch.unlink(missing_ok=True)
                return result

            stamp.write_text(signature)

        return run([
            GXX,
            *FLAGS,
            "-include", str(header),
            "-Winvalid-pch",
            str(source),
            "-o", str(exe)
        ])


if __name__ == "__main__":
    sys.exit(main())

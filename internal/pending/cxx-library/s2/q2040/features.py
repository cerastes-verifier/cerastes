#!/usr/bin/env python3
"""Writes names-features.tsv: for each `__cpp_*` name of names-cpp.tsv, the readers that define it in C++20, over libstdc++ and
libc++ (a name is listed for a reader that defines it over both).  These are the compilers' own predefinitions, listed with an
empty translation unit.  Needs the pinned build's environment (CERASTES_FE, CERASTES_VERIFY) and g++-16, g++-15, clang++-21."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent


def defined(cmd: list[str], source: Path) -> set[str]:
    out = subprocess.run([*cmd, str(source)], capture_output=True, text=True, check=True).stdout
    return {line.split()[1].split("(")[0] for line in out.splitlines() if line.startswith("#define ")}


def front(source: Path, library: list[str]) -> set[str]:
    words = subprocess.run([os.environ["CERASTES_VERIFY"], "--cerastes_print_edg_command", "c++20", *library],
                           capture_output=True, text=True, check=True).stdout.split("\n")
    words = [w for w in words if w and not w.startswith("-D__CERASTES__")]
    return defined([os.environ["CERASTES_FE"], *words, "--list_macros"], source)


def main() -> int:
    names = [line.split("\t")[0] for line in (HERE / "names-cpp.tsv").read_text().splitlines()]
    with tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR")) as tmp:
        source = Path(tmp) / "t.cpp"
        source.write_text("")
        libraries = ([], ["--stdlib=libc++"])
        compile_ = ["-std=c++20", "-dM", "-E"]
        readers = {"fe": front(source, libraries[0]) & front(source, libraries[1]),
                   "g++-16": defined(["g++-16", *compile_], source),
                   "g++-15": defined(["g++-15", *compile_], source),
                   "clang++-21": (defined(["clang++-21", *compile_], source)
                                  & defined(["clang++-21", "-stdlib=libc++", *compile_], source))}
    rows = [f"{n}\t{','.join(r for r, d in readers.items() if n in d)}\n" for n in sorted(names) if n.startswith("__cpp_")]
    (HERE / "names-features.tsv").write_text("".join(rows))
    return 0


if __name__ == "__main__":
    sys.exit(main())

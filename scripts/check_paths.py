#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Refuse tracked paths that Windows or a case-insensitive file system cannot hold (decision 0068, item 3).

    python3 scripts/check_paths.py [--worktree]

The repository is the one this script lives in, whatever the current directory.  The
tracked paths of cerastes and of every submodule (recursively, with the submodule's path as
prefix) are read with `git ls-files`, and each is refused when

  1. a name has a character Windows forbids: < > : " | ? * \\ or a control character;
  2. a name ends in a dot or a space (`._.`, the path that broke a Git for Windows clone);
  3. a name, up to its first dot, is a reserved device name (CON, PRN, AUX, NUL, COM0-COM9,
     LPT0-LPT9 with the superscript digits too, CONIN$, CONOUT$), whatever its case;
  4. two paths, or a path and another path's directory, are equal but for case (compared
     over the full path, across submodule boundaries);
  5. the full path is longer than MAX_PATH_LENGTH characters.

In cerastes' own entries only (EDG's tests have valid directories named `._...`):

  6. a symbolic link (Git for Windows checks it out as a text file);
  7. a file that is macOS metadata: a name starting with `._`, or `.DS_Store`.

With --worktree the checkout itself is checked too (cerastes' own entries only, except 10):

  8. every tracked file exists in the work tree;
  9. no file that is LF in the index has CR in the work tree (autocrlf);
 10. every submodule is checked out at its gitlink (`git submodule status --recursive`).

A problem is a line `check_paths.py: <path>: <what is wrong>` on stdout, sorted, and exit
status 1.  Exit status 2: a usage error, or git failed.
"""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Set, Tuple

ROOT = Path(__file__).resolve().parent.parent

# Windows' MAX_PATH of 260 less a checkout directory of up to 60 characters (decision 0068
# item 3); the longest path today is 178 characters, in EDG.
MAX_PATH_LENGTH = 200

FORBIDDEN_CHARACTERS = frozenset('<>:"|?*\\')
RESERVED_NAMES = frozenset(
    ["con", "prn", "aux", "nul", "conin$", "conout$"]
    + ["com%d" % i for i in range(10)]
    + ["lpt%d" % i for i in range(10)]
    + ["com¹", "com²", "com³", "lpt¹", "lpt²", "lpt³"])

# The same list as GIT_REDIRECTS in scripts/edg_tree.py: the variables that point git at
# another repository than the one -C names.
GIT_REDIRECTS = ("GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_OBJECT_DIRECTORY",
                 "GIT_ALTERNATE_OBJECT_DIRECTORIES", "GIT_COMMON_DIR", "GIT_NAMESPACE",
                 "GIT_PREFIX", "GIT_INTERNAL_SUPER_PREFIX", "GIT_QUARANTINE_PATH",
                 "GIT_REPLACE_REF_BASE")


class GitError(Exception):
    pass


def git(root: Path, args: List[str]) -> bytes:
    env = {k: v for k, v in os.environ.items() if k not in GIT_REDIRECTS}
    try:
        proc = subprocess.run(["git", "-C", str(root)] + args, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, check=False, env=env)
    except OSError as e:
        raise GitError("cannot run git: %s" % e)
    if proc.returncode != 0:
        raise GitError("git %s failed in %s: %s"
                       % (" ".join(args), root, proc.stderr.decode(errors="replace").strip()))
    return proc.stdout


def decode(raw: bytes) -> str:
    return raw.decode("utf-8", errors="surrogateescape")


def list_entries(root: Path) -> List[Tuple[str, str]]:
    """(mode, path) of every tracked entry of the repository at root, once per path."""
    seen: Dict[str, str] = {}
    for item in git(root, ["ls-files", "-s", "-z"]).split(b"\0"):
        if not item:
            continue
        meta, _, path = item.partition(b"\t")
        seen.setdefault(decode(path), meta.split(b" ")[0].decode())
    return [(mode, path) for path, mode in seen.items()]


def name_problems(component: str) -> List[str]:
    found: List[str] = []
    if any(c in FORBIDDEN_CHARACTERS or ord(c) < 32 for c in component):
        found.append("has a character that Windows forbids in a name")
    if component.endswith(".") or component.endswith(" "):
        found.append("ends in a dot or a space, which Windows refuses")
    if component.split(".")[0].casefold() in RESERVED_NAMES:
        found.append("is a reserved device name on Windows (CON, PRN, AUX, NUL, COMn, LPTn)")
    return found


def scan(root: Path, worktree: bool) -> Tuple[List[Tuple[str, str]], int, int]:
    """(problems as (path, what), paths checked, of them in submodules)."""
    found: List[Tuple[str, str]] = []
    paths: List[str] = []
    in_submodules = 0
    unchecked: Set[str] = set()

    def walk(repo: Path, prefix: str, own: bool) -> None:
        nonlocal in_submodules
        for mode, path in list_entries(repo):
            full = prefix + path
            paths.append(full)
            if not own:
                in_submodules += 1
            for component in path.split("/"):
                for what in name_problems(component):
                    found.append((full, "the name '%s' %s" % (component, what)))
            if own:
                last = path.rsplit("/", 1)[-1]
                if mode == "120000":
                    found.append((full, "is a symbolic link, which Git for Windows checks out as a text file"))
                if mode != "160000" and (last.startswith("._") or last == ".DS_Store"):
                    found.append((full, "is macOS metadata (a file named ._* or .DS_Store)"))
                if worktree and mode != "160000" and not os.path.lexists(repo / path):
                    found.append((full, "is tracked but missing from the work tree"))
            if mode == "160000":
                sub = repo / path
                if not (sub / ".git").exists():
                    found.append((full, "the submodule is not checked out"))
                    unchecked.add(full)
                else:
                    walk(sub, full + "/", False)

    walk(root, "", True)

    for full in sorted(set(paths)):
        if len(full) > MAX_PATH_LENGTH:
            found.append((full, "is %d characters long, more than the %d that a Windows checkout allows"
                          % (len(full), MAX_PATH_LENGTH)))

    spellings: Dict[str, Set[str]] = {}
    for full in set(paths):
        parts = full.split("/")
        for i in range(1, len(parts) + 1):
            spelled = "/".join(parts[:i])
            spellings.setdefault(spelled.casefold(), set()).add(spelled)
    for variants in spellings.values():
        if len(variants) > 1:
            ordered = sorted(variants)
            for one in ordered:
                others = [v for v in ordered if v != one]
                found.append((one, "equals %s but for case, which a case-insensitive file system cannot hold"
                              % ", ".join("'%s'" % v for v in others)))

    if worktree:
        out = decode(git(root, ["ls-files", "--eol", "-z"]))
        for item in out.split("\0"):
            if not item:
                continue
            meta, _, path = item.partition("\t")
            fields = meta.split()
            index = next((f[2:] for f in fields if f.startswith("i/")), "")
            work = next((f[2:] for f in fields if f.startswith("w/")), "")
            if index == "lf" and work in ("crlf", "mixed"):
                found.append((path, "is LF in the index but has CR in the work tree (core.autocrlf)"))
        status = decode(git(root, ["submodule", "status", "--recursive"]))
        for line in status.splitlines():
            if line[:1] in ("-", "+", "U"):
                rest = line[1:].split(" ", 1)[1] if " " in line[1:] else ""
                if rest.endswith(")") and " (" in rest:
                    rest = rest.rpartition(" (")[0]
                if rest in unchecked:
                    continue
                what = {"-": "the submodule is not checked out",
                        "+": "the submodule is checked out at another commit than its gitlink",
                        "U": "the submodule has merge conflicts"}[line[0]]
                found.append((rest, what))

    return sorted(set(found)), len(set(paths)), in_submodules


def problems(root: Path, worktree: bool = False) -> List[str]:
    """The problems of the repository at root, as sorted lines `<path>: <what is wrong>`."""
    found, _, _ = scan(Path(root), worktree)
    return ["%s: %s" % (path, what) for path, what in found]


def main(argv: List[str]) -> int:
    args = argv[1:]
    if args in (["-h"], ["--help"]):
        print(__doc__)
        return 0
    if any(a != "--worktree" for a in args) or len(args) > 1:
        print("usage: check_paths.py [--worktree]", file=sys.stderr)
        return 2
    try:
        found, total, in_submodules = scan(ROOT, bool(args))
    except GitError as e:
        print("check_paths.py: %s" % e, file=sys.stderr)
        return 2
    if found:
        for path, what in found:
            print("check_paths.py: %s: %s" % (path, what))
        return 1
    print("check_paths.py: %d paths checked (%d in submodules), none that Windows or a case-insensitive "
          "file system refuses" % (total, in_submodules))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))

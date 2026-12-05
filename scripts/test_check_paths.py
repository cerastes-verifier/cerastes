#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/check_paths.py (decision 0068, item 3).

Every rule has a refusing case and a passing near-miss, each in a throwaway git repository
(on Linux every bad name except NUL and `/` can be a real file).  The case collisions are
entries of the index only, never files: macOS's file system, where check.sh runs this test
too, is case-insensitive and would fold them into one file.  The script also runs as a
subprocess, for its exit status and output format, and the real repository must pass.

    python3 scripts/test_check_paths.py
"""

from __future__ import annotations

import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import check_paths as cp  # noqa: E402

REAL_ROOT = HERE.parent


def run(root: Path, *args: str) -> str:
    env = {k: v for k, v in os.environ.items() if k not in cp.GIT_REDIRECTS}
    proc = subprocess.run(["git", "-c", "protocol.file.allow=always", "-C", str(root)] + list(args),
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env, check=False)
    if proc.returncode != 0:
        raise RuntimeError("git %s: %s" % (" ".join(args), proc.stderr.decode(errors="replace")))
    return proc.stdout.decode(errors="replace")


def add_to_index(root: Path, index_only: dict) -> None:
    """Entries of the index with no file in the work tree (the names are read from the index)."""
    for name, content in index_only.items():
        proc = subprocess.run(["git", "-C", str(root), "hash-object", "-w", "--stdin"], input=content.encode(),
                              stdout=subprocess.PIPE, check=True,
                              env={k: v for k, v in os.environ.items() if k not in cp.GIT_REDIRECTS})
        run(root, "update-index", "--add", "--cacheinfo", "100644,%s,%s" % (proc.stdout.decode().strip(), name))


def make_repo(root: Path, files: dict, symlinks: dict = None, index_only: dict = None) -> Path:
    root.mkdir(parents=True, exist_ok=True)
    run(root, "init", "-q")
    run(root, "config", "user.name", "t")
    run(root, "config", "user.email", "t@example.com")
    run(root, "config", "core.autocrlf", "false")
    # an index that keeps names apart by case on macOS too
    run(root, "config", "core.ignorecase", "false")
    for name, content in files.items():
        p = root / name
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(content if isinstance(content, bytes) else content.encode())
    for name, target in (symlinks or {}).items():
        (root / name).parent.mkdir(parents=True, exist_ok=True)
        os.symlink(target, root / name)
    run(root, "add", "-A", "-f")
    add_to_index(root, index_only or {})
    run(root, "commit", "-q", "-m", "x", "--allow-empty")
    return root


class Fixture(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)

    def repo(self, files, symlinks=None, name="main", index_only=None) -> Path:
        return make_repo(self.base / name, files, symlinks, index_only)

    def refused(self, root, needle, worktree=False) -> None:
        found = cp.problems(root, worktree)
        self.assertTrue(any(needle in line for line in found), "%r not in %r" % (needle, found))

    def passes(self, root, worktree=False) -> None:
        self.assertEqual(cp.problems(root, worktree), [])

    def with_submodule(self, own, sub_files, sub_symlinks=None, path="sub", own_index_only=None,
                       sub_index_only=None) -> Path:
        sub = make_repo(self.base / "subsrc", sub_files, sub_symlinks, sub_index_only)
        root = self.repo(own)
        run(root, "submodule", "add", "-q", str(sub), path)
        add_to_index(root, own_index_only or {})
        run(root, "commit", "-q", "-m", "sub")
        return root


class Rule1(Fixture):
    def test_forbidden_characters(self):
        for bad in ["a:b", "a|b", "a?b", "a*b", 'a"b', "a<b", "a>b", "a\\b", "a\x01b"]:
            with self.subTest(bad=bad):
                root = self.repo({bad: "x"}, name="r" + str(abs(hash(bad))))
                self.refused(root, "forbids")

    def test_near_miss(self):
        self.passes(self.repo({"a-b_c.d": "x", "dir/é.txt": "x"}))


class Rule2(Fixture):
    def test_trailing_dot_or_space(self):
        self.refused(self.repo({"a.": "x"}, name="d"), "ends in a dot or a space")
        self.refused(self.repo({"a ": "x"}, name="s"), "ends in a dot or a space")
        self.refused(self.repo({"d./a": "x"}, name="dd"), "ends in a dot or a space")
        self.refused(self.repo({"x/._.": "x"}, name="ad"), "ends in a dot or a space")

    def test_near_miss(self):
        self.passes(self.repo({".a": "x", "a.b": "x", "a b": "x"}))


class Rule3(Fixture):
    def test_reserved(self):
        for i, bad in enumerate(["aux", "AUX.c", "com1.txt", "lpt¹", "d/Nul.tar.gz", "CONIN$", "com0"]):
            with self.subTest(bad=bad):
                self.refused(self.repo({bad: "x"}, name="r%d" % i), "reserved device name")

    def test_near_miss(self):
        self.passes(self.repo({"auxiliary.c": "x", "com10": "x", "con_x": "x", "x.aux": "x", "lpt": "x"}))


class Rule4(Fixture):
    def test_case_twins(self):
        self.refused(self.repo({}, index_only={"A.txt": "1", "a.txt": "2"}), "but for case")

    def test_directory_collision(self):
        self.refused(self.repo({}, index_only={"Doc/a": "1", "doc/b": "2"}), "but for case")

    def test_path_vs_directory(self):
        self.refused(self.repo({}, index_only={"doc": "1", "Doc/b": "2"}), "but for case")

    def test_near_miss(self):
        self.passes(self.repo({"a.txt": "1", "b.txt": "2", "doc/a": "3", "doc/b": "4"}))

    def test_across_submodule_boundary(self):
        root = self.with_submodule({"o": "1"}, {"f": "1"}, own_index_only={"SUB/x": "1"})
        self.refused(root, "but for case")

    def test_submodule_content_vs_own(self):
        root = self.with_submodule({"o": "1"}, {}, sub_index_only={"A": "1", "a": "2"})
        self.refused(root, "sub/A")


class Rule5(Fixture):
    def test_length(self):
        long_path = "d/" + "x" * (cp.MAX_PATH_LENGTH + 1 - 2)
        self.assertEqual(len(long_path), 201)
        self.refused(self.repo({long_path: "x"}, name="long"), "201 characters")
        ok = long_path[:-1]
        self.passes(self.repo({ok: "x"}, name="ok"))

    def test_prefix_counts(self):
        # 190 characters inside the submodule, 3 more with "sub/" and 10 own: over 200 in total
        inner = "y" * 198
        root = self.with_submodule({"o": "1"}, {inner: "1"})
        self.refused(root, "202 characters")


class Rule6(Fixture):
    def test_symlink(self):
        root = self.repo({"t": "x"}, symlinks={"l": "t"})
        self.refused(root, "symbolic link")

    def test_allowed_in_submodule(self):
        root = self.with_submodule({"o": "1"}, {"t": "x"}, sub_symlinks={"l": "t"})
        self.passes(root)


class Rule7(Fixture):
    def test_metadata_files(self):
        self.refused(self.repo({"d/._x.c": "x"}, name="a"), "macOS metadata")
        self.refused(self.repo({".DS_Store": "x"}, name="b"), "macOS metadata")

    def test_near_miss(self):
        self.passes(self.repo({"._dir/x.c": "x", "a._b": "x", "DS_Store": "x"}))

    def test_allowed_in_submodule(self):
        self.passes(self.with_submodule({"o": "1"}, {"._x": "x", ".DS_Store": "y"}))


class Rule8(Fixture):
    def test_deleted_file(self):
        root = self.repo({"a": "1", "b": "2"})
        (root / "b").unlink()
        self.passes(root)
        self.refused(root, "missing from the work tree", worktree=True)

    def test_near_miss(self):
        self.passes(self.repo({"a": "1"}), worktree=True)


class Rule9(Fixture):
    def test_crlf_copy_of_lf_file(self):
        root = self.repo({"a.sh": "x\ny\n"})
        (root / "a.sh").write_bytes(b"x\r\ny\r\n")
        self.passes(root)
        self.refused(root, "has CR in the work tree", worktree=True)

    def test_mixed(self):
        root = self.repo({"a.sh": "x\ny\n"})
        (root / "a.sh").write_bytes(b"x\r\ny\n")
        self.refused(root, "has CR in the work tree", worktree=True)

    def test_committed_crlf_passes(self):
        root = self.repo({"a.log": b"x\r\ny\r\n"})
        self.passes(root, worktree=True)


class Rule10(Fixture):
    def test_uninitialized_submodule(self):
        root = self.with_submodule({"o": "1"}, {"f": "1"})
        clone = self.base / "clone"
        run(self.base, "clone", "-q", str(root), str(clone))
        self.refused(clone, "sub: the submodule is not checked out")
        self.refused(clone, "sub: the submodule is not checked out", worktree=True)
        found = cp.problems(clone, worktree=True)
        self.assertEqual(len([line for line in found if line.startswith("sub:")]), 1)

    def test_other_commit(self):
        root = self.with_submodule({"o": "1"}, {"f": "1"})
        sub = root / "sub"
        run(sub, "config", "user.name", "t")
        run(sub, "config", "user.email", "t@example.com")
        (sub / "g").write_text("2")
        run(sub, "add", "g")
        run(sub, "commit", "-q", "-m", "more")
        self.passes(root)
        self.refused(root, "another commit than its gitlink", worktree=True)

    def test_near_miss(self):
        self.passes(self.with_submodule({"o": "1"}, {"f": "1"}), worktree=True)

    def test_submodule_content_is_checked(self):
        self.refused(self.with_submodule({"o": "1"}, {"x/aux.c": "1"}), "sub/x/aux.c")


class Script(Fixture):
    def test_real_repository_passes(self):
        self.assertEqual(cp.problems(REAL_ROOT), [])

    def test_output_and_status(self):
        # the script reads the repository it lives in: copy it into a fixture
        root = self.repo({"ok": "1"})
        (root / "scripts").mkdir()
        script = root / "scripts" / "check_paths.py"
        script.write_bytes((HERE / "check_paths.py").read_bytes())
        run(root, "add", "scripts")
        proc = subprocess.run([sys.executable, "-I", str(script)], stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, check=False, cwd=str(self.base))
        self.assertEqual(proc.returncode, 0, proc.stderr)
        self.assertRegex(proc.stdout.decode(), r"^check_paths\.py: \d+ paths checked \(0 in submodules\), none that ")
        run(root, "commit", "-q", "-m", "s")
        (root / "d").mkdir()
        (root / "d" / "._.").write_text("x")
        run(root, "add", "-f", "-A")
        # the case twin of "ok" goes into the index only: macOS's file system would fold an "Ok" file into "ok"
        add_to_index(root, {"Ok": "y"})
        proc = subprocess.run([sys.executable, "-I", str(script)], stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, check=False, cwd=str(self.base))
        self.assertEqual(proc.returncode, 1)
        lines = proc.stdout.decode().splitlines()
        self.assertEqual(lines, sorted(lines))
        self.assertTrue(all(line.startswith("check_paths.py: ") for line in lines), lines)
        self.assertTrue(any(line.startswith("check_paths.py: d/._.: ") and "dot or a space" in line
                            for line in lines), lines)
        self.assertTrue(any("'Ok'" in line and "but for case" in line for line in lines), lines)

    def test_usage_error(self):
        proc = subprocess.run([sys.executable, "-I", str(HERE / "check_paths.py"), "--bogus"],
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False)
        self.assertEqual(proc.returncode, 2)
        self.assertIn(b"usage", proc.stderr)

    def test_help(self):
        proc = subprocess.run([sys.executable, "-I", str(HERE / "check_paths.py"), "-h"],
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False)
        self.assertEqual(proc.returncode, 0)
        self.assertIn(b"--worktree", proc.stdout)

    def test_git_failure_is_an_error(self):
        with self.assertRaises(cp.GitError):
            cp.problems(self.base / "does-not-exist")


if __name__ == "__main__":
    unittest.main()

#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Removes one fix of the audits at a time from mutate.py (in a temporary copy) and runs the typed-locals self-tests:
each removal must make a test fail.   python3 removals.py [-j N]"""
import argparse, concurrent.futures, shutil, subprocess, sys, tempfile
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parents[4] / "scripts"
REMOVALS = [  # (what, text, replacement)
    ("every open bracket, not one", "if not all(tokens[rev_pair[k] - 1].text", "if around and not any(tokens[rev_pair[k] - 1].text"),
    ("the ? of an initializer", 'self.op(k, "?", "<")  # `c ?', 'self.op(k, "<")  # `c ?'),
    ("the < of an initializer", 'self.op(k, "?", "<")  # `c ?', 'self.op(k, "?")  # `c ?'),
    ("the refusal after an inner comma", "                self.refuse(k, end)\n                return\n            k += 1", "                return\n            k += 1"),
    ("the < of a declarator", 'k = end if self.op(k, "<") else self.after(k)', "k = self.after(k)"),
    ("using enum", '("using", "enum")', '("using", "enum_")'),
    ("a template cut by a brace", 'span[0].text in (">", ">>", ",")', 'span[0].text in ("@",)'),
    ("the bracket of the function itself", "if not all(tokens[rev_pair[k] - 1]", "if False and not all(tokens[rev_pair[k] - 1]"),
    ("a macro of the file before the function", "or tokens[rev_pair[k] - 1].text in file_facts(src).macros", ""),
    ("the bracket the scan began in", "if rev_pair.get(k, o) <= u]", "if False]"),
    ("the include before the use", "all(t.start > since", "all(t.start > -1"),
    ("no #if before the include", "            if not conditional:", "            if True:"),
    ("a directive that names the macro", "since is not None and name not in named", "since is not None"),
    ("every annotation is the macro", "and t.text not in facts.annotations for t in span", "and False for t in span"),
    ("comments that end elsewhere", "or _UNSURE_COMMENT_RE.search(src)", ""), ("_Pragma", '("import", "_Pragma")', '("import",)'),
    ("-D behind quotes", "in shlex.split(line)", "in line.split()"),
    ("a statement with [[", 'if any(self.op(k, "[") and self.op(k + 1, "[") for k in range(i, end)):', "if False:"),
    ("the ghost word of an attribute", 'or any("ghost" in w for w in words)', ""),
    ("the closed list of prefixes", "if not self.word(i, *_ANNOTATION_PREFIXES):", "if False:"),
    ("the closed list of statements", "elif not self.word(i, *_ANNOTATION_STATEMENTS):", "elif False:"),
    ("words of Python", "or t.text in _PYTHON_WORDS", ""), ("the suffix of a name", r'r"\b(\d+)[uUlL]+\b"', r'r"(\d+)[uUlL]+\b"'),
    ("a condition with =", 'if self.op(lo, "=", "{"):', "if False:"), ("raw strings", '("R", "u8R", "uR", "UR", "LR")', '("R",)')]


def run(item):
    what, text, new = item
    source = (SCRIPTS / "mutate.py").read_text()
    if source.count(text) != 1:
        return what, f"the text occurs {source.count(text)} times"
    with tempfile.TemporaryDirectory() as tmp:
        for name in ("run_tests.py", "test_mutate.py"):
            shutil.copy(SCRIPTS / name, tmp)
        (Path(tmp) / "mutate.py").write_text(source.replace(text, new))
        done = subprocess.run([sys.executable, "-B", f"{tmp}/test_mutate.py", "TypedLocalsTests", "TypedClauseOffsetTests"],
                              capture_output=True, text=True, timeout=100)
    failed = sum(line.startswith(("FAIL:", "ERROR:")) for line in done.stderr.splitlines())
    return what, "" if done.returncode and failed else "NO TEST FAILS"


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=8)
    if run(("nothing", "import argparse", "import argparse"))[1] == "":
        sys.exit("the self-tests fail without any removal: nothing can be concluded")
    with concurrent.futures.ThreadPoolExecutor(ap.parse_args().j) as pool:
        results = list(pool.map(run, REMOVALS))
    bad = [r for r in results if r[1]]
    print(f"{len(results)} removals, {len(bad)} that no test notices")
    for what, why in bad:
        print("  ", what, "-", why)
    sys.exit(bool(bad))

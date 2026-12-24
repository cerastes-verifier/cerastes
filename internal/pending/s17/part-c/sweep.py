#!/usr/bin/env python3
"""The test-mutator's `run_contracts.py --sweep`, from a copy beside this file, with a frozen include directory in place of
$CERASTES_INCLUDE_DIR.  usage: sweep.py <include-dir> <run_contracts arguments>"""
import os, sys
from pathlib import Path

W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17")
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(W / "scripts")]
import run_contracts as rc  # noqa: E402
import run_tests as rt  # noqa: E402

rc.HERE = W / "scripts"
include = str(Path(sys.argv[1]).resolve())
assert (Path(include) / "cerastes_run.h").is_file()
rc.include_flags = lambda env: ["-I", include, "-I", rt.vlibc_include_dir(env)]
rt.install_stop_handlers()
sys.exit(rc.main(sys.argv[2:]))

#!/usr/bin/env python3
"""The frozen tree's own run_tests.py on one scratch driver: harness4.py <base-v1|x-v1|x-s16|x-s15> <run_tests.py arguments...>.
After the planning's harness3.py, re-pointed; the env file is il-analyst/env/<name>.sh and the build tree's stamp checks are off."""
import os, sys
from pathlib import Path
sys.dont_write_bytecode = True
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library")
A = W / "build/cxx-library/s1/il-analyst"
envfile = A / "env" / f"{sys.argv[1]}.sh"
os.environ["ANALYST_ENV_SH"] = str(envfile)
os.environ["CERASTES_EDG_SRC"] = str(W / "third_party/edg")
os.environ["PYTHONDONTWRITEBYTECODE"] = "1"
sys.path.insert(0, str(A / "tree" / "scripts"))
import run_tests as rt
rt.ENV_SH = envfile
rt.edg_tree_problem = lambda *a, **k: None
rt.edg_stamp_problem = lambda *a, **k: None
rt.install_stop_handlers()
sys.exit(rt.main(sys.argv[2:]))

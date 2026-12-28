#!/usr/bin/env python3
"""Spike 3b: the snapshot's own run_tests.py with one of the scratch drivers (its env file), the stamp checks of the build tree off.
usage: harness.py <v1|s16|s15> <run_tests.py arguments...>"""
import sys
from pathlib import Path
S = Path("/tmp/claude-1000/s/094487129815/scratchpad")
sys.path.insert(0, str(S / "tree3" / "scripts"))
import run_tests as rt
rt.ENV_SH = S / "s3" / f"env3-{sys.argv[1]}.sh"
rt.edg_tree_problem = lambda *a, **k: None
rt.edg_stamp_problem = lambda *a, **k: None
rt.install_stop_handlers()
sys.exit(rt.main(sys.argv[2:]))

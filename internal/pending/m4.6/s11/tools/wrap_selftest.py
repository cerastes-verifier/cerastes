"""Run scripts/test_run_tests.py against a frozen binary directory.
usage: wrap_selftest.py <frozen dir> [unittest args...]
Copies build/env.sh with CERASTES_VERIFY and CERASTES_FE pointed at <frozen dir>, sets run_tests.ENV_SH to it
BEFORE test_run_tests is imported (its e2e gates are evaluated at import)."""
import re, sys
from pathlib import Path
W = Path("/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6")
frozen = Path(sys.argv[1]).resolve()
sys.path.insert(0, str(W / "scripts"))
import run_tests as rt
out = []
for line in (W / "build/env.sh").read_text().splitlines():
    m = re.match(r'^export (\w+)="(.*)"$', line)
    if m and m.group(1) == "CERASTES_VERIFY":
        line = f'export CERASTES_VERIFY="{frozen / "cerastes"}"'
    elif m and m.group(1) == "CERASTES_FE":
        line = f'export CERASTES_FE="{frozen / "cerastes-fe"}"'
    out.append(line)
env = W / ("build/m4.6/s11/tools/env-st-" + frozen.name + ".sh")
env.write_text("\n".join(out) + "\n")
rt.ENV_SH = env
import unittest
import test_run_tests
unittest.main(module=test_run_tests, argv=["x", *sys.argv[2:]])

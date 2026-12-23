"""run_tests.py against a frozen binary directory: wrap_run_tests.py <frozen dir> [run_tests args...]"""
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
env = W / ("build/m4.6/s11/tools/env-rt-" + frozen.name + ".sh")
env.write_text("\n".join(out) + "\n")
rt.ENV_SH = env
sys.argv = ["run_tests.py", *sys.argv[2:]]
sys.exit(rt.main())

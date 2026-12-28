import sys
from pathlib import Path
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/scripts")
import run_tests
run_tests.ENV_SH = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s4/frozen/base/env.sh")
sys.exit(run_tests.main(sys.argv[1:]))

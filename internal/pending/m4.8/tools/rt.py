# rt.py <env.sh> [--no-twins] <run_tests arguments>: scripts/run_tests.py with another env file (frozen binaries);
# --no-twins skips the dangling-twin check for files that stand outside tests/ until they are copied in.
import os, sys
from pathlib import Path
W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8')
sys.path.insert(0, str(W / 'scripts'))
import run_tests
args = sys.argv[1:]
run_tests.ENV_SH = Path(args.pop(0)).resolve()
if args and args[0] == '--no-twins':
    args.pop(0)
    run_tests.twin_problem = lambda *a, **k: None
os.chdir(W)
sys.argv = ['run_tests.py'] + args
run_tests.install_stop_handlers()
sys.exit(run_tests.main())

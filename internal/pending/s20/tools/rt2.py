# As tools/rt.py, and every `cerastes verify` run's time is printed (run with CERASTES_TIME_SCALE=1).
import os, sys
from pathlib import Path
# RT_ROOT: the checkout whose scripts and tests are run (the lane holds no worktree, only the shipped checkouts)
W = Path(os.environ.get('RT_ROOT', '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20'))
sys.path.insert(0, str(W / 'scripts'))
import run_tests
args = sys.argv[1:]
run_tests.ENV_SH = Path(args.pop(0)).resolve()
run_tests.SLOWEST_RUNS_SHOWN = 100000
# the lane has no git checkout of third_party/edg, and the binaries are frozen
run_tests.edg_stamp_problem = lambda *a, **k: None
os.chdir(W)
sys.argv = ['run_tests.py'] + args
run_tests.install_stop_handlers()
sys.exit(run_tests.main())

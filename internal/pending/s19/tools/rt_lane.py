# rt_lane.py ENV_FILE run_tests-arguments...: on the lane only; scripts/run_tests.py with another env file (a frozen binary).
import os, sys
from pathlib import Path
W = Path('/work/cerastes')
sys.path.insert(0, str(W / 'scripts'))
import run_tests
run_tests.ENV_SH = Path(sys.argv[1]).resolve()
os.chdir(W)
sys.argv = ['run_tests.py'] + sys.argv[2:]
run_tests.install_stop_handlers()
sys.exit(run_tests.main())

# rtc.py <checkout> <env.sh> <run_tests arguments>: <checkout>/scripts/run_tests.py over the checkout's own tests, with another env file (frozen binaries).
import os, sys
from pathlib import Path
C = Path(sys.argv[1]).resolve()
env = Path(sys.argv[2]).resolve()
sys.path.insert(0, str(C / 'scripts'))
import run_tests
run_tests.ENV_SH = env
os.chdir(C)
sys.argv = ['run_tests.py'] + sys.argv[3:]
run_tests.install_stop_handlers()
sys.exit(run_tests.main())

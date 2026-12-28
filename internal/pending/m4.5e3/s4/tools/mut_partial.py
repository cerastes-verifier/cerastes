# viper_mutate.py with every mutant's result appended to a file as it completes, so that a run cut at the time box keeps what it did.
import dataclasses, json, sys, threading
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/scripts')
import viper_mutate as vm

partial = sys.argv[1]
original = vm.Result
lock = threading.Lock()


def recorded(*a, **k):
    r = original(*a, **k)
    with lock, open(partial, 'a') as f:
        f.write(json.dumps(dataclasses.asdict(r)) + '\n')
    return r


vm.Result = recorded
vm.rt.install_stop_handlers()
sys.exit(vm.main(sys.argv[2:]))

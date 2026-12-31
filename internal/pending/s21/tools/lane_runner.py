# lane_runner.py: the part of lane_tests.sh that runs in the lane's container (and its summary, on this workstation).
#   run <dir> <jobs>      the tests of <dir>/list, one run_tests.py a test, side by side; <dir>/results.tsv and <dir>/out/*.log
#   one <tree> <args...>  run_tests.py of <tree>, its env.sh being <tree>/build/env.sh, without the EDG tree checks
#   summary <dir> <list>  one line a test; exit 0, 1 (a fail) or 75 (not measured, or not run)
import concurrent.futures, datetime, fcntl, os, signal, subprocess, sys, time
from pathlib import Path

LONG_S = 200           # a test slower than this is worth a line
TEST_LIMIT_S = int(os.environ.get('TEST_LIMIT_S') or 3600)    # a backstop over run_tests.py's own limits
FINAL = ('pass', 'fail')


def one(tree, args):
    tree = Path(tree).resolve()
    sys.path.insert(0, str(tree / 'scripts'))
    import run_tests
    # the build is frozen elsewhere and the lane has no EDG tree: the two staleness checks have nothing to look at
    run_tests.edg_stamp_problem = lambda *a, **k: None
    run_tests.edg_tree_problem = lambda *a, **k: None
    os.chdir(tree)
    sys.argv = ['run_tests.py'] + args
    run_tests.install_stop_handlers()
    return run_tests.main()


def key_of(test):
    return test.replace('/', '__')


def read_results(d):
    res = {}
    f = Path(d) / 'results.tsv'
    if f.exists():
        for line in f.read_text().splitlines():
            part = line.split('\t')
            if len(part) >= 4:
                res[part[0]] = (part[1], int(part[2]), float(part[3]))
    return res


def cap():
    hour = datetime.datetime.now(datetime.timezone.utc).hour
    return 4 if 5 <= hour < 21 else 16


def cgroup(name, field=None):
    try:
        text = Path('/sys/fs/cgroup', name).read_text()
    except OSError:
        return 0
    if field is None:
        return 0 if text.strip() == 'max' else int(text)
    return next((int(l.split()[1]) for l in text.splitlines() if l.split()[0] == field), 0)


def take_slot():
    """A slot of the row (over every runner of the lane), as many as the box allows at this hour."""
    while True:
        limit = cap() if os.getloadavg()[0] < 130 else 4
        full = cgroup('memory.max') and cgroup('memory.max') - cgroup('memory.current') < 6 << 30
        if not full:
            for i in range(limit):
                handle = open(f'/lane/slots/{i}', 'a')
                try:
                    fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
                    return handle
                except OSError:
                    handle.close()
        time.sleep(5)


def run_one(d, test, lock):
    if (d / 'stop').exists():
        return
    slot = take_slot()
    try:
        if (d / 'stop').exists():
            return
        key = key_of(test)
        oom = cgroup('memory.events', 'oom_kill')
        start = time.monotonic()
        # the image sets CERASTES_CI_PROFILE and CERASTES_JOBS; a profile's exclusions would turn a failure into "diverges"
        env = {k: v for k, v in os.environ.items() if not k.startswith('CERASTES_')}
        env.update(HOME='/lane/tmp', TMPDIR='/lane/tmp')
        cmd = [sys.executable, __file__, 'one', str(d / 'tree'), '-v', '-j', '1', '--long', '--vpr-dir', f'build/lt/{key}/vpr',
               '--time-limit-report', f'build/lt/{key}/lost', test]
        with open(d / 'out' / f'{key}.log', 'wb') as log:
            proc = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, env=env, start_new_session=True)
            try:
                rc = proc.wait(timeout=TEST_LIMIT_S)
            except subprocess.TimeoutExpired:
                proc.send_signal(signal.SIGTERM)    # run_tests.py stops its tool groups
                try:
                    proc.wait(timeout=60)
                except subprocess.TimeoutExpired:
                    os.killpg(proc.pid, signal.SIGKILL)
                    proc.wait()
                rc = 124
        secs = time.monotonic() - start
        if rc == 0:
            status = 'pass'
        elif rc in (75, 124) or rc < 0 or cgroup('memory.events', 'oom_kill') != oom:
            status = 'not-measured'
        elif rc == 1:
            status = 'fail'
        else:
            status = 'usage'
        with lock:
            with open(d / 'results.tsv', 'a') as out:
                out.write(f'{test}\t{status}\t{rc}\t{secs:.1f}\n')
            done = len(read_results(d))
            print(f'{datetime.datetime.now(datetime.timezone.utc):%H:%M:%S} {done} done; {status} {secs:.0f}s {test}', flush=True)
    finally:
        slot.close()


def run(d, jobs):
    import threading
    d = Path(d)
    guard = open(d / 'lock', 'a')
    try:
        fcntl.flock(guard, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        print('lane_runner: this run is going already')
        return 2
    done = read_results(d)
    todo = [t for t in (d / 'list').read_text().splitlines() if done.get(t, ('',))[0] not in FINAL]
    print(f'lane_runner: {len(todo)} tests to run, {jobs} jobs (box cap now {cap()})', flush=True)
    lock = threading.Lock()
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        list(pool.map(lambda t: run_one(d, t, lock), todo))
    print('lane_runner: DONE', flush=True)
    return 0


def summary(d, listing):
    res = read_results(d)
    tests = Path(listing).read_text().split()
    count = {}
    for t in tests:
        status, _, secs = res.get(t, ('not-run', 0, 0.0))
        count[status] = count.get(status, 0) + 1
        note = f'  (over {LONG_S} s)' if secs > LONG_S else ''
        print(f'{status:12} {secs:8.1f}  {t}{note}')
    print(', '.join(f'{v} {k}' for k, v in sorted(count.items())) + f' of {len(tests)}; logs in {d}/out')
    if count.get('fail') or count.get('usage'):
        return 1
    return 0 if count.get('pass', 0) == len(tests) else 75


if __name__ == '__main__':
    what, rest = sys.argv[1], sys.argv[2:]
    if what == 'one':
        sys.exit(one(rest[0], rest[1:]))
    if what == 'run':
        sys.exit(run(rest[0], int(rest[1])))
    if what == 'summary':
        sys.exit(summary(rest[0], rest[1]))
    sys.exit('lane_runner.py: run, one or summary')

import sys, time, threading
sys.path.insert(0, 'scripts')
import run_tests as rt
times = {}
lock = threading.Lock()
orig = rt.run_one
def timed(path, *a, **k):
    t = time.monotonic()
    try:
        return orig(path, *a, **k)
    finally:
        with lock:
            times[str(path)] = time.monotonic() - t
rt.run_one = timed
t0 = time.monotonic()
rc = rt.main(sys.argv[1:])
print('TOTAL wall %.1f s' % (time.monotonic() - t0))
for p, s in sorted(times.items(), key=lambda kv: -kv[1]):
    print('TIME %6.1f s  %s' % (s, p))
sys.exit(rc)

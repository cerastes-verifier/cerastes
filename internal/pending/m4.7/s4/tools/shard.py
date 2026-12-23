"""test_lint_viper whole, in N processes: each takes every N-th test of the discovered order (classes are interleaved, so the costs spread)."""
import sys, unittest
sys.path.insert(0, "scripts")
import test_lint_viper as m

def flat(s):
    for t in s:
        if isinstance(t, unittest.TestSuite):
            yield from flat(t)
        else:
            yield t

tests = list(flat(unittest.defaultTestLoader.loadTestsFromModule(m)))
k, n = int(sys.argv[1]), int(sys.argv[2])
print(f"discovered {len(tests)}, shard {k} of {n}", file=sys.stderr, flush=True)
r = unittest.TextTestRunner(verbosity=1).run(unittest.TestSuite(tests[k::n]))
sys.exit(0 if r.wasSuccessful() else 1)

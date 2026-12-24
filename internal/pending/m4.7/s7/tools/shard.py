# usage: shard.py <scripts-dir> <module> <n> <i>: run shard i of n of the module's tests (by test id, round robin)
import sys, unittest

# (a guard: a test that starts worker processes re-imports this file as their main module, which must not run the suite again)
if __name__ == "__main__":
    sys.path.insert(0, sys.argv[1])
    mod = __import__(sys.argv[2])
    n, i = int(sys.argv[3]), int(sys.argv[4])
    def walk(s):
        for t in s:
            if isinstance(t, unittest.TestSuite):
                yield from walk(t)
            else:
                yield t
    tests = list(walk(unittest.defaultTestLoader.loadTestsFromModule(mod)))
    suite = unittest.TestSuite(tests[i::n])
    r = unittest.TextTestRunner(verbosity=1).run(suite)
    print(f"SHARD {i}/{n} of {len(tests)}: ran {r.testsRun}, failures {len(r.failures)}, errors {len(r.errors)}")

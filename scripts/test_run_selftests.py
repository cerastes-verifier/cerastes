#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The self-test of scripts/run_selftests.py (decision 0016 item 16): a test that does not run, or does not count, makes
the run red.  Every case runs the runner over suites it writes into a temporary directory."""

from __future__ import annotations

import ast
import collections
import contextlib
import io
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import textwrap
import unittest
from pathlib import Path
from unittest import mock

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import run_selftests as rs  # noqa: E402

HEAD = """\
import os, signal, sys, time, unittest
from pathlib import Path
HERE = Path(__file__).resolve().parent
def mark(text):
    with open(HERE / "log", "a") as f:
        f.write(text + "\\n")
"""
TAIL = """
if __name__ == "__main__":
    unittest.main()
"""

GREEN = """
class Plain(unittest.TestCase):
    def test_a(self):
        mark(self.id())

    def test_b(self):
        mark(self.id())

class Other(unittest.TestCase):
    @unittest.skip("not here")
    def test_skipped(self):
        pass

    @unittest.expectedFailure
    def test_expected(self):
        self.assertTrue(False)

    def test_subtests(self):
        mark(self.id())
        for i in range(3):
            with self.subTest(i=i):
                self.assertLess(i, 3)
"""


class Fakes(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name).resolve()

    def suite(self, name: str, body: str) -> None:
        (self.dir / f"{name}.py").write_text(HEAD + textwrap.dedent(body) + TAIL, encoding="utf-8")

    def run_over(self, suites=("test_a",), split=None, alone=None, jobs=2) -> "tuple[int, str]":
        out = io.StringIO()
        status = rs.run(rs.Table(self.dir, tuple(suites), split or {}, alone or {}), jobs, out)
        return status, out.getvalue()

    def log(self) -> list[str]:
        path = self.dir / "log"
        return path.read_text().splitlines() if path.exists() else []

    def red(self, *needles: str, **kwargs) -> str:
        status, out = self.run_over(**kwargs)
        self.assertEqual(status, 1, out)
        self.assertIn("run_selftests: FAILED", out)
        self.assertNotIn("run_selftests: OK", out)
        for needle in needles:
            self.assertIn(needle, out)
        return out


class GreenTests(Fakes):
    def test_every_test_runs_once_and_is_counted(self):
        self.suite("test_a", GREEN)
        self.suite("test_b", "class B(unittest.TestCase):\n    def test_one(self):\n        mark(self.id())\n")
        status, out = self.run_over(("test_a", "test_b"))
        self.assertEqual(status, 0, out)
        self.assertIn("test_a: 5 of 5 tests run, 0 failures, 0 errors, 1 skipped, 1 expected failures, "
                      "0 unexpected successes, 2 units", out)
        self.assertIn("test_b: 1 of 1 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, "
                      "0 unexpected successes, 1 units", out)
        self.assertIn("run_selftests: OK: 2 suites, 6 tests in 3 units", out)
        self.assertEqual(collections.Counter(self.log()),
                         collections.Counter(["test_a.Plain.test_a", "test_a.Plain.test_b", "test_a.Other.test_subtests",
                                              "test_b.B.test_one"]))
        # the suite lines come last, in the table's order
        lines = out.splitlines()
        self.assertTrue(lines[-3].startswith("test_a: ") and lines[-2].startswith("test_b: "), out)

    def test_the_units_are_reported_in_the_tables_order_whatever_ends_first(self):
        self.suite("test_a", "class Slow(unittest.TestCase):\n    def test_x(self):\n        time.sleep(1)\n")
        self.suite("test_b", "class Fast(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        status, out = self.run_over(("test_a", "test_b"))
        self.assertEqual(status, 0, out)
        self.assertLess(out.index("ok    test_a.Slow"), out.index("ok    test_b.Fast"), out)

    def test_a_split_class_runs_each_test_once_and_pays_its_setup_in_each_share(self):
        body = "class S(unittest.TestCase):\n    @classmethod\n    def setUpClass(cls):\n        mark('setup')\n"
        body += "".join(f"    def test_{i}(self):\n        mark(self.id())\n" for i in range(7))
        self.suite("test_a", body)
        status, out = self.run_over(split={("test_a", "S"): 3})
        self.assertEqual(status, 0, out)
        self.assertIn("ok    test_a.S [1/3]: 3 tests", out)
        self.assertIn("ok    test_a.S [3/3]: 2 tests", out)
        self.assertIn("test_a: 7 of 7 tests run", out)
        self.assertIn("3 units", out)
        log = collections.Counter(self.log())
        self.assertEqual(log.pop("setup"), 3)
        self.assertEqual(log, collections.Counter(f"test_a.S.test_{i}" for i in range(7)))

    def test_load_tests_and_generated_classes_are_listed(self):
        self.suite("test_a", """
            class Base(unittest.TestCase):
                pass
            def body(self):
                mark(self.id())
            def load_tests(loader, tests, pattern):
                made = type("Made", (unittest.TestCase,), {"test_made": body})
                tests.addTests(loader.loadTestsFromTestCase(made))
                return tests
            """)
        status, out = self.run_over()
        self.assertEqual(status, 0, out)
        self.assertEqual(self.log(), ["test_a.Made.test_made"])

    def test_the_environment_of_the_caller_reaches_the_units(self):
        body = ("class {0}(unittest.TestCase):\n    def test_x(self):\n"
                "        self.assertEqual(os.environ.get('CERASTES_REQUIRE_E2E'), 'fake-value')\n")
        self.suite("test_a", body.format("Pooled") + body.format("Alone"))
        with mock.patch.dict(os.environ, {"CERASTES_REQUIRE_E2E": "fake-value"}):
            status, out = self.run_over(alone={("test_a", "Alone"): "time"})
        self.assertEqual(status, 0, out)
        self.assertIn("test_a: 2 of 2 tests run", out)

    def test_a_pooled_unit_gets_one_job_and_a_class_that_runs_alone_gets_the_callers(self):
        # a test that starts provers or run_tests.py must not take the whole job count again in each unit of the pool
        body = ("class {0}(unittest.TestCase):\n    def test_x(self):\n"
                "        mark('{0} %s' % os.environ.get('CERASTES_JOBS'))\n")
        self.suite("test_a", body.format("Pooled") + body.format("Alone"))
        for given, alone in (("7", "7"), (None, "None")):
            with self.subTest(given=given), mock.patch.dict(os.environ, {}):
                os.environ.pop("CERASTES_JOBS", None)
                if given:
                    os.environ["CERASTES_JOBS"] = given
                (self.dir / "log").unlink(missing_ok=True)
                status, out = self.run_over(alone={("test_a", "Alone"): "time"})
                self.assertEqual(status, 0, out)
                self.assertEqual(sorted(self.log()), [f"Alone {alone}", "Pooled 1"])

    def test_a_class_that_runs_alone_starts_after_the_pool_is_empty(self):
        span = ("class {0}(unittest.TestCase):\n    def test_x(self):\n        start = time.monotonic()\n"
                "        time.sleep({1})\n        mark('{0} %r %r' % (start, time.monotonic()))\n")
        # the classes that run alone are first in the table, so a runner that pooled them would start them at once
        self.suite("test_a", span.format("Alone1", 0.3) + span.format("Alone2", 0.3))
        self.suite("test_b", span.format("Pooled1", 1.0) + span.format("Pooled2", 1.0))
        status, out = self.run_over(("test_a", "test_b"), jobs=4,
                                    alone={("test_a", "Alone1"): "time", ("test_a", "Alone2"): "time"})
        self.assertEqual(status, 0, out)
        self.assertIn("(alone)", out)
        spans = {name: (float(a), float(b)) for name, a, b in (line.split() for line in self.log())}
        pooled_end = max(spans["Pooled1"][1], spans["Pooled2"][1])
        first, second = sorted((spans["Alone1"], spans["Alone2"]))
        self.assertGreaterEqual(first[0], pooled_end)
        self.assertGreaterEqual(second[0], first[1])

    def test_what_a_unit_leaves_running_is_killed(self):
        self.suite("test_a", "import subprocess\nclass L(unittest.TestCase):\n    def test_x(self):\n"
                             "        child = subprocess.Popen(['sleep', '60'])\n"
                             "        (HERE / 'pid').write_text(str(child.pid))\n")
        status, out = self.run_over()
        self.assertEqual(status, 0, out)
        pid = int((self.dir / "pid").read_text())
        deadline = time.monotonic() + 10
        state = "?"
        while time.monotonic() < deadline:
            state = subprocess.run(["ps", "-o", "stat=", "-p", str(pid)], capture_output=True, text=True).stdout.strip()
            if not state or state.startswith("Z"):
                break
            time.sleep(0.05)
        self.assertTrue(not state or state.startswith("Z"), state)


class RedTests(Fakes):
    """Each of these is a run that would be green if the runner did not look."""

    def test_a_failing_test_is_red_and_its_units_output_is_shown(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    def test_x(self):\n        print('the words of the test')\n"
                             "        self.fail('this one')\n")
        self.red("FAIL  test_a.F", "1 failures, 0 errors", "test_a.F.test_x", "the words of the test", "this one")

    def test_a_failing_test_of_a_class_that_runs_alone_is_red(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    def test_x(self):\n        self.fail('alone and red')\n")
        self.red("FAIL  test_a.F", "(alone)", "alone and red", "1 units failed", alone={("test_a", "F"): "time"})

    def test_a_named_class_that_two_classes_match_is_red(self):
        # the second class of the name comes from another module: the table cannot say which one it means
        (self.dir / "helper.py").write_text("import unittest\nclass A(unittest.TestCase):\n    def test_y(self):\n        pass\n")
        self.suite("test_a", "from helper import A as Theirs\nclass A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("the list of classes that run alone names test_a.A, which matches 2 classes", alone={("test_a", "A"): "time"})
        self.red("the split table names test_a.A, which matches 2 classes", split={("test_a", "A"): 2})

    def test_ids_exchanged_between_units_are_red_at_the_suite_though_the_count_fits(self):
        # each unit runs what it is given, so only the suite's comparison of the ids can see that one ran twice and one never
        self.suite("test_a", "class S(unittest.TestCase):\n    def test_x(self):\n        pass\n    def test_y(self):\n        pass\n")
        honest = rs.units_of

        def twice_the_first(table, suite, listed):
            units, problems = honest(table, suite, listed)
            units[1].ids = list(units[0].ids)
            return units, problems

        with mock.patch.object(rs, "units_of", side_effect=twice_the_first):
            self.red("test_a: 2 tests are listed and 2 ran; not run: test_a.S.test_y; not listed or run twice: test_a.S.test_x",
                     "0 units failed, 1 other problems", split={("test_a", "S"): 2})

    def test_a_package_of_a_suites_name_is_red(self):
        # importlib takes the package, `python3 test_a.py` the file: the failing test of the file must not be left out
        self.suite("test_a", "class F(unittest.TestCase):\n    def test_x(self):\n        self.fail('the file')\n")
        (self.dir / "test_a").mkdir()
        (self.dir / "test_a" / "__init__.py").write_text(
            "import unittest\nclass F(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("test_a cannot be listed", f"not {self.dir / 'test_a.py'}: the tests of the suite file would not run")

    def test_an_error_in_a_test_is_red(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    def test_x(self):\n        sys.exit(0)\n")
        self.red("0 failures, 1 errors")

    def test_failing_subtests_are_red_and_counted(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    def test_x(self):\n        for i in range(3):\n"
                             "            with self.subTest(i=i):\n                self.assertEqual(i, 0)\n")
        # the test itself is named as the one that failed, not as one without an outcome
        out = self.red("2 failures, 0 errors", "0 unexpected successes: test_a.F.test_x", "test_a: 1 of 1 tests run, 2 failures")
        self.assertNotIn("have no outcome", out)

    def test_an_unexpected_success_is_red(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    @unittest.expectedFailure\n    def test_x(self):\n"
                             "        pass\n")
        self.red("1 unexpected successes", "test_a.F.test_x")

    def test_an_error_in_setupclass_is_red(self):
        self.suite("test_a", "class F(unittest.TestCase):\n    @classmethod\n    def setUpClass(cls):\n"
                             "        raise RuntimeError('no set up')\n    def test_x(self):\n        pass\n")
        self.red("1 of its 1 tests did not run", "no set up", "test_a: 0 of 1 tests run")

    def test_a_skip_from_setupclass_is_red(self):
        # its tests are listed and never start: a decorator skips them one by one, and that is counted
        self.suite("test_a", "class F(unittest.TestCase):\n    @classmethod\n    def setUpClass(cls):\n"
                             "        raise unittest.SkipTest('no tool')\n    def test_x(self):\n        pass\n")
        self.red("1 of its 1 tests did not run")

    def test_a_unit_killed_by_a_signal_is_red(self):
        self.suite("test_a", "class K(unittest.TestCase):\n    def test_x(self):\n"
                             "        os.kill(os.getpid(), signal.SIGKILL)\n")
        self.red("FAIL  test_a.K", "it printed no tally (killed by signal 9)", "test_a: 0 of 1 tests run",
                 "1 tests are listed and 0 ran")

    def test_a_unit_that_exits_0_without_a_tally_is_red_whatever_it_prints(self):
        self.suite("test_a", "class K(unittest.TestCase):\n    def test_x(self):\n"
                             "        print('{\"ran\": [\"test_a.K.test_x\"], \"tests_run\": 1}')\n"
                             "        print('ok    test_a.K: 1 tests')\n        print('OK', file=sys.stderr)\n"
                             "        sys.stdout.flush()\n        os._exit(0)\n")
        self.red("it printed no tally (exit status 0)")

    def test_a_test_dropped_between_the_listing_and_the_run_is_red(self):
        self.suite("test_a", """
            class D(unittest.TestCase):
                def test_a(self):
                    pass
                def test_b(self):
                    pass
            def load_tests(loader, tests, pattern):
                if (HERE / "listed").exists():
                    return unittest.TestSuite([D("test_a")])
                (HERE / "listed").touch()
                return tests
            """)
        self.red("1 of its 2 tests did not run: test_a.D.test_b", "2 tests are listed and 1 ran")

    def test_a_test_run_twice_is_red(self):
        self.suite("test_a", """
            class D(unittest.TestCase):
                def test_a(self):
                    pass
            def load_tests(loader, tests, pattern):
                if (HERE / "listed").exists():
                    return unittest.TestSuite([D("test_a"), D("test_a")])
                (HERE / "listed").touch()
                return tests
            """)
        self.red("1 runs of tests it was not given: test_a.D.test_a", "1 tests are listed and 2 ran")

    def test_an_id_listed_twice_is_red(self):
        self.suite("test_a", "class D(unittest.TestCase):\n    def test_a(self):\n        pass\n"
                             "def load_tests(loader, tests, pattern):\n"
                             "    return unittest.TestSuite([D('test_a'), D('test_a')])\n")
        self.red("test_a lists test_a.D.test_a 2 times")

    def test_a_suite_that_cannot_be_imported_is_red(self):
        self.suite("test_a", "import no_such_module_at_all\n")
        self.suite("test_b", "class B(unittest.TestCase):\n    def test_x(self):\n        mark('b ran')\n")
        self.red("test_a cannot be listed (exit status 1)", "no_such_module_at_all", suites=("test_a", "test_b"))
        self.assertEqual(self.log(), ["b ran"])

    def test_a_suite_class_of_its_own_is_red(self):
        self.suite("test_a", "class D(unittest.TestCase):\n    def test_a(self):\n        pass\n"
                             "class Mine(unittest.TestSuite):\n    pass\n"
                             "def load_tests(loader, tests, pattern):\n    return Mine([D('test_a')])\n")
        self.red("test_a holds a suite class of its own (Mine)")

    def test_a_load_tests_that_raises_is_red_at_the_listing(self):
        # unittest turns it into a test of its own that fails when run: the listing refuses it
        self.suite("test_a", "class D(unittest.TestCase):\n    def test_a(self):\n        pass\n"
                             "def load_tests(loader, tests, pattern):\n    raise RuntimeError('cannot load')\n")
        self.red("test_a cannot be listed", "the loader could not load a test", "cannot load")

    def test_a_suite_with_no_test_is_red(self):
        self.suite("test_a", "")
        self.red("test_a lists no test")

    def test_a_suite_file_that_the_table_lacks_is_red_and_nothing_runs(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        mark('ran')\n")
        self.suite("test_new", "class N(unittest.TestCase):\n    def test_x(self):\n        mark('ran')\n")
        self.red("test_new.py is on disk and not in the table of suites", "no test ran")
        self.assertEqual(self.log(), [])

    def test_a_suite_of_the_table_with_no_file_is_red(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("test_gone is in the table and there is no test_gone.py", suites=("test_a", "test_gone"))

    def test_a_suite_twice_in_the_table_is_red(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("test_a is in the table 2 times", suites=("test_a", "test_a"))

    def test_an_empty_table_is_red(self):
        self.red("the table holds no suite", suites=())

    def test_a_class_named_to_run_alone_that_does_not_exist_is_red(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("the list of classes that run alone names test_a.Gone, which matches 0 classes",
                 alone={("test_a", "Gone"): "time"})

    def test_a_class_named_to_be_split_that_does_not_exist_is_red(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        self.red("the split table names test_a.Gone, which matches 0 classes", split={("test_a", "Gone"): 2})

    def test_a_split_into_fewer_than_two_parts_or_of_a_class_that_runs_alone_is_red(self):
        self.suite("test_a", "class A(unittest.TestCase):\n    def test_x(self):\n        pass\n")
        for n in (0, 1, True, "2"):
            with self.subTest(n=n):
                self.red("not 2 or more", split={("test_a", "A"): n})
        self.red("test_a.A is both split and run alone", split={("test_a", "A"): 2}, alone={("test_a", "A"): "time"})


class TallyTests(unittest.TestCase):
    """`check_tally` on tallies that no honest run writes: each check has its own case."""

    def setUp(self):
        self.unit = rs.Unit("test_a", "A", 1, 1, ["test_a.A.x", "test_a.A.y"])
        self.good = {"ran": ["test_a.A.x", "test_a.A.y"], "outcomes": {"test_a.A.x": "ok", "test_a.A.y": "skip"},
                     "tests_run": 2, "failures": 0, "errors": 0, "skipped": 1, "expected_failures": 0,
                     "unexpected_successes": 0}

    def problems(self, status=0, **change) -> str:
        return "; ".join(rs.check_tally(self.unit, status, {**self.good, **change}))

    def test_an_id_exchanged_for_another_is_refused_though_the_count_fits(self):
        text = self.problems(ran=["test_a.A.x", "test_a.A.z"], outcomes={"test_a.A.x": "ok", "test_a.A.z": "ok"})
        self.assertIn("1 of its 2 tests did not run: test_a.A.y", text)
        self.assertIn("1 runs of tests it was not given: test_a.A.z", text)

    def test_a_good_tally_passes(self):
        self.assertEqual(self.problems(), "")

    def test_each_wrong_tally_is_refused(self):
        self.assertIn("did not run: test_a.A.y", self.problems(ran=["test_a.A.x"], tests_run=1))
        self.assertIn("was not given: test_a.A.z", self.problems(ran=[*self.good["ran"], "test_a.A.z"], tests_run=3))
        self.assertIn("unittest counted 1 tests, 2 started", self.problems(tests_run=1))
        self.assertIn("have no outcome: test_a.A.y", self.problems(outcomes={"test_a.A.x": "ok"}))
        self.assertIn("1 failures", self.problems(status=1, failures=1))
        self.assertIn("1 errors", self.problems(status=1, errors=1))
        self.assertIn("1 unexpected successes", self.problems(status=1, unexpected_successes=1))
        for outcome in ("failure", "error", "unexpected success"):
            with self.subTest(outcome):
                text = self.problems(status=1, outcomes={"test_a.A.x": "ok", "test_a.A.y": outcome})
                self.assertIn(": test_a.A.y", text)
        self.assertIn("against its own tally", self.problems(status=1))
        self.assertIn("against its own tally", self.problems(status=0, failures=1))
        self.assertIn("against its own tally", self.problems(status=-9))

    def test_a_tally_of_another_shape_is_refused(self):
        for tally in ([], {}, {**self.good, "extra": 1}, {**self.good, "failures": None},
                      {**self.good, "failures": -1}, {**self.good, "errors": False}, {**self.good, "ran": "x"}):
            with self.subTest(tally=str(tally)[:80]):
                self.assertIn("cannot be read", "; ".join(rs.check_tally(self.unit, 0, tally)))


class OneResultTests(Fakes):
    def test_a_child_writes_its_result_once(self):
        # a forked copy of a unit that ran on to the end must not replace the tally
        path = str(self.dir / "result")
        rs.write_once(path, 1)
        with self.assertRaises(FileExistsError):
            rs.write_once(path, 2)
        self.assertEqual((self.dir / "result").read_text(), "1")


class CommandLineTests(Fakes):
    def main(self, *argv: str) -> "tuple[int, str]":
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = rs.main(list(argv))
        return status, out.getvalue() + err.getvalue()

    def test_there_is_no_filter_and_a_job_count_is_a_positive_number(self):
        with mock.patch.object(rs, "run", side_effect=AssertionError("ran")):
            for argv in (["test_a"], ["--jobs", "0"], ["--jobs", "-1"], ["--jobs"], ["--jobs", "2", "test_a"],
                         ["--serial", "test_a"], ["-k", "x"]):
                with self.subTest(argv=argv):
                    self.assertEqual(self.main(*argv)[0], 2)
            with mock.patch.dict(os.environ, {"CERASTES_JOBS": "two"}):
                status, text = self.main()
            self.assertEqual(status, 2)
            self.assertIn("CERASTES_JOBS", text)

    def test_the_job_count_is_the_option_or_the_variable(self):
        seen = []
        with mock.patch.object(rs, "run", side_effect=lambda table, jobs: seen.append((table, jobs)) or 0):
            with mock.patch.dict(os.environ, {"CERASTES_JOBS": "7"}):
                self.assertEqual(self.main()[0], 0)
                self.assertEqual(self.main("--jobs", "3")[0], 0)
        self.assertEqual([jobs for _table, jobs in seen], [7, 3])
        table = seen[0][0]
        self.assertEqual((table.directory, table.suites, table.split, table.alone),
                         (HERE, rs.SUITES, rs.SPLIT, rs.ALONE))

    def serial(self, *suites: str) -> "tuple[int, str]":
        done = subprocess.run(
            [sys.executable, "-c",
             "import sys\nsys.path.insert(0, sys.argv[1])\nimport run_selftests as rs\nfrom pathlib import Path\n"
             "sys.exit(rs.run_serial(rs.Table(Path(sys.argv[2]), tuple(sys.argv[3:]))))",
             str(HERE), str(self.dir), *suites], capture_output=True, text=True)
        return done.returncode, done.stdout + done.stderr

    def test_serial_runs_each_suite_and_stops_at_the_first_that_fails(self):
        ok = "class A(unittest.TestCase):\n    def test_x(self):\n        mark('{0}')\n"
        self.suite("test_a", ok.format("a"))
        self.suite("test_b", ok.format("b") + "        self.fail('no')\n")
        self.suite("test_c", ok.format("c"))
        status, text = self.serial("test_a", "test_b", "test_c")
        self.assertEqual(status, 1, text)
        self.assertIn("run_selftests: FAILED: test_b", text)
        self.assertEqual(self.log(), ["a", "b"])
        (self.dir / "test_b.py").unlink()
        status, text = self.serial("test_a", "test_c")
        self.assertEqual(status, 0, text)
        self.assertEqual(self.log(), ["a", "b", "a", "c"])
        status, text = self.serial("test_a")  # test_c.py is on disk and not in the table
        self.assertEqual(status, 1, text)
        self.assertEqual(self.log(), ["a", "b", "a", "c"])


# runs the runner's own `__main__` block over a stand-in `main` that runs the fake suites of a directory
STOP_STUB = """import sys
from pathlib import Path
script, directory = sys.argv[1], Path(sys.argv[2])
sys.path.insert(0, str(Path(script).parent))
head, tail = open(script).read().split('\\nif __name__ == "__main__":\\n')
ns = {"__name__": "__main__", "__file__": script}
sys.modules["__main__"].__dict__.update(ns)
import run_selftests as rs
ns.update({k: v for k, v in vars(rs).items() if not k.startswith("__")})
ns["main"] = lambda argv: rs.run(rs.Table(directory, ("test_a",)), 2)
sys.argv = [script]
exec(compile("if True:\\n" + tail, script, "exec"), ns)
"""


class StopTests(Fakes):
    def alive(self, pid: int) -> bool:
        state = subprocess.run(["ps", "-o", "stat=", "-p", str(pid)], capture_output=True, text=True).stdout.strip()
        return bool(state) and not state.startswith("Z")

    def test_a_stopped_run_kills_its_units_and_what_they_started(self):
        # the units are in sessions of their own, where the signal does not reach
        self.suite("test_a", "import subprocess\nclass L(unittest.TestCase):\n    def test_x(self):\n"
                             "        child = subprocess.Popen(['sleep', '60'])\n"
                             "        (HERE / 'pids.part').write_text('%d %d' % (os.getpid(), child.pid))\n"
                             "        (HERE / 'pids.part').rename(HERE / 'pids')\n        time.sleep(60)\n")
        (self.dir / "stub.py.txt").write_text(STOP_STUB)
        # a stopped runner leaves its temporary directory: it goes into this test's, which is removed
        runner = subprocess.Popen([sys.executable, str(self.dir / "stub.py.txt"), str(HERE / "run_selftests.py"),
                                   str(self.dir)], stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                  env={**os.environ, "TMPDIR": str(self.dir)}, start_new_session=True)
        pids = []
        try:
            deadline = time.monotonic() + 60
            while not (self.dir / "pids").exists() and time.monotonic() < deadline:
                time.sleep(0.05)
            pids = [int(p) for p in (self.dir / "pids").read_text().split()]
            runner.send_signal(signal.SIGTERM)
            self.assertEqual(runner.wait(timeout=60), 143)
            deadline = time.monotonic() + 30
            while any(self.alive(p) for p in pids) and time.monotonic() < deadline:
                time.sleep(0.05)
            self.assertEqual([p for p in pids if self.alive(p)], [])
        finally:
            for pid in pids:
                with contextlib.suppress(ProcessLookupError):
                    os.kill(pid, signal.SIGKILL)
            runner.kill()
            runner.communicate()


class ProcessTests(Fakes):
    """check.sh trusts one exit status for every suite: the script itself, as a process, over a fake suite for each name of
    its own table (a copy of the script in the temporary directory: its suites are the files beside it)."""

    def setUp(self):
        super().setUp()
        shutil.copy(HERE / "run_selftests.py", self.dir / "run_selftests.py")

    def fakes(self, red: "tuple[str, str] | None" = None) -> None:
        """Every suite of the table, with every class that SPLIT and ALONE name; the test of the class `red` fails."""
        for suite in rs.SUITES:
            classes = sorted({cls for named, cls in [*rs.SPLIT, *rs.ALONE] if named == suite} | {"Pooled"})
            self.suite(suite, "".join(
                f"class {cls}(unittest.TestCase):\n    def test_x(self):\n        {'self.fail()' if (suite, cls) == red else 'pass'}\n"
                for cls in classes))

    def script(self, *argv: str) -> "tuple[int, str]":
        done = subprocess.run([sys.executable, str(self.dir / "run_selftests.py"), *argv], capture_output=True, text=True,
                              timeout=300, env={**os.environ, "PYTHONPATH": str(HERE), "TMPDIR": str(self.dir)})
        return done.returncode, done.stdout + done.stderr

    def test_the_exit_status_of_the_script_is_the_verdict(self):
        pooled, alone = ("test_lintcmp", "Pooled"), sorted(rs.ALONE)[0]
        for argv, ok in ((("--jobs", "4"), "run_selftests: OK: "), (("--serial",), "one after the other")):
            with self.subTest(argv=argv, red=None):
                self.fakes()
                status, text = self.script(*argv)
                self.assertEqual(status, 0, text)
                self.assertIn(ok, text)
            for red in (pooled, alone):
                with self.subTest(argv=argv, red=red):
                    self.fakes(red)
                    status, text = self.script(*argv)
                    self.assertEqual(status, 1, text)
                    self.assertIn("run_selftests: FAILED", text)
                    self.assertNotIn("run_selftests: OK", text)
        self.assertNotIn(pooled, rs.ALONE)


class TheRealTableTests(unittest.TestCase):
    def test_the_table_holds_every_suite_on_disk_and_this_one(self):
        self.assertEqual(rs.table_problems(rs.Table(HERE, rs.SUITES, rs.SPLIT, rs.ALONE)), [])
        self.assertEqual(sorted(rs.SUITES), sorted(p.stem for p in HERE.glob("test_*.py")))
        self.assertIn(Path(__file__).stem, rs.SUITES)

    def test_every_class_the_tables_name_is_a_class_of_its_suite(self):
        classes = {}
        for suite, cls in [*rs.SPLIT, *rs.ALONE]:
            if suite not in classes:
                tree = ast.parse((HERE / f"{suite}.py").read_text(encoding="utf-8"))
                classes[suite] = collections.Counter(n.name for n in tree.body if isinstance(n, ast.ClassDef))
            with self.subTest(f"{suite}.{cls}"):
                self.assertEqual(classes[suite][cls], 1)


if __name__ == "__main__":
    unittest.main()

# Record 0011 item 4: the two failure paths of question 1020's comparison that had no test (M4.8 session 1, lane A, test-mutator-V-2).
# To be appended to scripts/test_run_tests.py after TwoReadingsDriverTests (not run inside that file; the same steps ran standalone on
# the frozen base: lane-a/sig/test_readings_signal.py, test_readings_driver_signal.py).
class TwoReadingsFailurePathTests(unittest.TestCase):
    """A reading that cannot be made is a tool failure (exit 3), never a skip.  A FIFO named `stdlib.h` in a `-I` directory
    is opened by the reading with the user's directories first alone (cerastes itself reads vlibc's), which then waits for a
    writer: the child is killed, or the driver is signalled, or the reading passes its time limit."""

    REGEN = "--cerastes_verify_selftest=silicon_timeout"

    @classmethod
    def setUpClass(cls):
        cls.env = rt.load_env()

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.tmp = Path(tmp.name)
        (self.tmp / "inc").mkdir()
        os.mkfifo(self.tmp / "inc" / "stdlib.h")
        (self.tmp / "p.c").write_text("#include <cerastes.h>\n#include <stdlib.h>\nint main(void) { return 0; }\n")

    def start(self, *options):
        p = subprocess.Popen([self.env["CERASTES_VERIFY"], "verify", "p.c", "--std=c23", "-I", str(self.tmp / "inc"), self.REGEN,
                              *options], cwd=self.tmp, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=self.env,
                             start_new_session=True)
        self.addCleanup(lambda: p.poll() is None and (os.killpg(p.pid, signal.SIGKILL), p.wait()))
        return p

    @staticmethod
    def children(pid):
        out = []
        for d in os.listdir("/proc"):
            if d.isdigit():
                try:
                    with open(f"/proc/{d}/stat") as f:
                        fields = f.read().rsplit(")", 1)[1].split()
                    if int(fields[1]) == pid and fields[0] != "Z":
                        out.append(int(d))
                except OSError:
                    pass
        return sorted(out)

    def blocked(self, p):
        # the other readings finish; the one that opened the FIFO stays: wait until the set of children has stood for 2 s
        stable, last, end = 0, None, time.monotonic() + 60
        while p.poll() is None and time.monotonic() < end:
            kids = self.children(p.pid)
            stable = stable + 1 if kids and kids == last else 0
            last = kids
            if stable >= 20 and len(kids) == 1:
                return kids[0]
            time.sleep(0.1)
        self.fail("no single reading stayed blocked on the FIFO")

    def reading_dir(self, child):
        for a in Path(f"/proc/{child}/cmdline").read_bytes().split(b"\0"):
            if a.startswith(b"/tmp/cerastes-readings-"):
                return Path(a.decode()).parent
        self.fail("the child's listing is not under /tmp/cerastes-readings-*")

    @staticmethod
    def gone(pid):
        # the driver sends SIGKILL and exits without waiting: give the kernel a moment
        end = time.monotonic() + 10
        while time.monotonic() < end:
            try:
                if Path(f"/proc/{pid}/stat").read_text().rsplit(")", 1)[1].split()[0] == "Z":
                    return True
            except OSError:
                return True
            time.sleep(0.05)
        return False

    def end(self, p):
        out, err = p.communicate(timeout=rt.VERIFY_TIMEOUT_S)
        self.assertEqual(p.returncode, 3, out + err)
        self.assertNotIn("error #", err)
        return err

    def test_a_reading_killed_by_a_signal_is_a_tool_failure(self):
        p = self.start()
        child = self.blocked(p)
        work = self.reading_dir(child)
        os.kill(child, signal.SIGKILL)
        self.assertIn("the preprocessor was killed by a signal (the program was not checked)", self.end(p))
        self.assertFalse(work.exists())

    def test_a_signal_to_the_driver_ends_the_reading_and_removes_its_directory(self):
        for sig in (signal.SIGINT, signal.SIGTERM):
            with self.subTest(sig=sig):
                p = self.start()
                child = self.blocked(p)
                work = self.reading_dir(child)
                os.kill(p.pid, sig)
                self.assertIn("interrupted (the program was not checked)", self.end(p))
                self.assertTrue(self.gone(child), "the reading outlived the driver")
                self.assertFalse(work.exists())

    def test_twin_a_plain_header_is_read_and_nothing_fails(self):
        # the twin of both: with nothing in the directory the same program passes the readings and reaches Silicon's hook
        (self.tmp / "inc" / "stdlib.h").unlink()
        p = self.start()
        self.assertIn("Silicon did not finish", p.communicate(timeout=rt.VERIFY_TIMEOUT_S)[1])

    # The time limit (300 s) needs a hook in src/driver to be testable in less than five minutes; see the report. With the hook
    # `readings_timeout` (the readings' limit is 0 s, as `silicon_timeout` is Silicon's):
    #
    # def test_a_reading_past_its_time_limit_is_a_tool_failure(self):
    #     p = self.start("--cerastes_verify_selftest=readings_timeout")
    #     self.assertIn("the preprocessor did not finish within 0 seconds (the program was not checked)", self.end(p))

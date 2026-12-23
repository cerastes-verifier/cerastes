"""run_tests.py with each `cerastes verify` run timed (a line `TIME <seconds> <test> <mode option>` on stderr).
usage (from the repository root): timed.py <run_tests.py arguments>"""
import sys
import time

sys.path.insert(0, "scripts")
import run_tests as rt  # noqa: E402

original = rt.run_in_group


def timed(cmd, *args, **kwargs):
    start = time.monotonic()
    try:
        return original(cmd, *args, **kwargs)
    finally:
        if "verify" in cmd:
            words = [c for c in cmd[cmd.index("verify") + 1:] if not c.startswith("--keep-vpr")]
            print(f"TIME {time.monotonic() - start:.1f} {' '.join(words)}", file=sys.stderr, flush=True)


rt.run_in_group = timed
sys.exit(rt.main(sys.argv[1:]))

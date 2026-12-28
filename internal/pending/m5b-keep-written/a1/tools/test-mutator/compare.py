#!/usr/bin/env python3
"""compare.py <build label> <generated test file>...: run the test's source with each of its option sets on the lane's
stock cpfe and diff the listing against <file>.expected, event by event.  Regenerate with gen_event.py --expected."""
import pathlib
import re
import subprocess
import sys

remote = pathlib.Path(__file__).resolve().parent.parent / "remote.sh"
for name in sys.argv[2:]:
    path = pathlib.Path(name)
    src = path.read_text()
    all_options = re.search(r"^//options_all:(.*)$", src, re.M)[1].split()
    want = pathlib.Path(name + ".expected").read_text().splitlines()
    for case, options in enumerate(re.search(r"^//options:(.*)$", src, re.M)[1].split(":"), 1):
        r = subprocess.run([str(remote), sys.argv[1], name, *options.split(), *all_options], capture_output=True,
                           text=True, timeout=600)
        got = [ln for ln in r.stdout.splitlines() if ln.startswith("preprocessing event:")]
        errors = [ln for ln in r.stdout.splitlines() if ": error" in ln]
        bad = [i for i in range(max(len(got), len(want)))
               if i >= len(got) or i >= len(want) or got[i] != want[i]]
        print(f"== {path.name} case {case}: status {r.returncode}, events {len(got)}/{len(want)}, differing {len(bad)}, "
              f"errors {len(errors)}")
        for i in bad:
            print(f"  [{i + 1}] got  {got[i] if i < len(got) else '(none)'}")
            print(f"  [{i + 1}] want {want[i] if i < len(want) else '(none)'}")

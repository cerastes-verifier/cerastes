# usage: flips.py <cerastes binary> <file>...: runs `verify` with no prover and prints the diagnostics with their lines
import re, subprocess, sys
binary = sys.argv[1]
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1"
for f in sys.argv[2:]:
    head = []
    for line in open(f):
        if not line.startswith("//"):
            break
        head.append(line.rstrip("\n"))
    expect = [l[len("// expect: "):] for l in head if l.startswith("// expect: ")]
    modes = [l[len("// mode: "):] for l in head if l.startswith("// mode: ")]
    modes = [m.strip() for m in modes[0].split(",")] if modes else (["c++20"] if f.endswith(".cpp") else ["c23", "c++20"])
    options = [w for l in head if l.startswith("// verify-options: ") for w in l[len("// verify-options: "):].split()]
    for mode in modes:
        run = subprocess.run([S + "/tools/memrun", binary, "verify", f, "--std=" + mode, *options,
                              "--cerastes_verify_selftest=silicon_timeout"], capture_output=True, text=True, timeout=300)
        got = [f"{m.group(3).replace('#', '')}{'' if m.group(2) == 'error' else ' (warning)'} @ L{m.group(1)}"
               for m in re.finditer(r'", line (\d+)(?: \(col\. \d+\))?: (error|warning) (#[\w-]+)', run.stderr)]
        print(f"FILE {f.split('/tests/')[-1]} [{mode}] exit {run.returncode}")
        print("  expect:", "; ".join(expect))
        print("  got   :", "; ".join(got) if got else run.stderr.strip()[-300:])

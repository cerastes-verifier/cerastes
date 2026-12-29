#!/usr/bin/env python3
"""Commit 1's proof: the final cut against Step 0's lists of the tip (edg-backend-e/out/tip-*).  Driven by proof-c1.sh.

    proof_c1.py record <bin-dir> <out-file>      scripts/rejections.py's record, accepted programs marked
    proof_c1.py texts <bin-dir> <out-dir>        the raw output of the same runs
    proof_c1.py extra <bin-dir> <out-dir>        the rejected and front-end runs outside rejections.py's directories
    proof_c1.py listing <fe> <out-dir>           the walker listing of every .c/.cpp under tests/ and doc/
    proof_c1.py compare <out> <expected-file> <root> [<root> ...]

Run with the working directory set to the checkout under proof (its tests, doc and scripts are used).  No Silicon: every
rejected-kind run gets the driver's `silicon_timeout` hook, so a program that is accepted ends at once with exit 3 and is
recorded as `<accepted: Silicon not run>`, which is the form of Step 0's tip record.  JOBS (default 12) sets the pool."""
import re
import concurrent.futures, fnmatch, os, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path.cwd() / "scripts"))
import rejections as rj  # noqa: E402
import run_tests as rt  # noqa: E402

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1")
TIP = S / "edg-backend-e" / "out"
STEP0_REV = "6be6ba957d"
LANE = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-lane"
FORK = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork"
JOBS = int(os.environ.get("JOBS", "12"))
HOOK = "--cerastes_verify_selftest=silicon_timeout"
HOOK_MESSAGE = "Silicon did not finish within 0 seconds"
ADDITIVE = ("vlibc_source_fixture", "system_fixture")
ACCEPTED = "<accepted: Silicon not run>"

real_command = rj.command
real_evaluate = rj.evaluate


def command(run, bin_dir, root):
    cmd = real_command(run, bin_dir, root)
    if run.kind == "rejected":
        other = [o for o in run.exp.verify_options
                 if o.startswith("--cerastes_verify_selftest=") and o.split("=", 1)[1] not in ADDITIVE]
        if other:
            sys.exit(f"proof_c1.py: {rt.rel(run.path)} has its own self-test hook {other}: the silicon_timeout hook "
                     "would replace it; decide by hand")
        cmd = [*cmd, HOOK]
    return cmd


def evaluate(run, proc, registry):
    if run.kind == "rejected" and proc.returncode == 3 and HOOK_MESSAGE in proc.stderr:
        res = rj.Result(run)
        res.lines = [(rt.rel(run.path), run.mode, ACCEPTED, 0, "")]
        res.mismatch = ["expected a rejection, but the program was accepted (Silicon not run)"]
        return res
    return real_evaluate(run, proc, registry)


def capture(cmd):
    try:
        p = subprocess.run(cmd, cwd=rt.ROOT, capture_output=True, text=True, errors="replace", timeout=600)
    except subprocess.TimeoutExpired:
        return "TIMEOUT", "", ""
    return p.returncode, p.stdout, p.stderr


def write_runs(out, runs, commands):
    out.mkdir(parents=True, exist_ok=False)

    def one(pair):
        run, cmd = pair
        rc, so, se = capture(cmd)
        name = rt.rel(run[0]).replace("/", "__") + "." + run[1] + ".txt"
        (out / name).write_text(f"# {' '.join(cmd)}\n# exit {rc}\n{so}\n---stderr---\n{se}")
        return str(rc)
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        codes = list(ex.map(one, zip(runs, commands)))
    print(len(runs), "runs", {c: codes.count(c) for c in sorted(set(codes))})


def do_record(bin_dir, out):
    rj.command = command
    rj.evaluate = evaluate
    rt.install_stop_handlers()
    return rj.main([out, "--bin-dir", bin_dir, "-j", str(JOBS)])


def do_texts(bin_dir, out):
    runs, _notes, failures = rj.collect()
    if failures:
        sys.exit("\n".join(failures))
    write_runs(Path(out), [(r.path, r.mode) for r in runs],
               [command(r, Path(bin_dir), rt.ROOT) for r in runs])
    return 0


def do_extra(bin_dir, out):
    bin_dir = Path(bin_dir)
    covered = {(r.path.resolve(), r.mode) for r in rj.collect()[0]}
    runs, commands = [], []
    for f in sorted(rt.discover(rt.default_paths()).tests):
        exp = rt.read_header(f)
        if (not isinstance(exp, rt.Expectation) or exp.kind not in ("rejected", "frontend-diag")
                or exp.platform not in (None, rt.HOST_PLATFORM)):
            continue
        for mode in exp.modes:
            if (f.resolve(), mode) in covered:
                continue
            kind = "rejected" if exp.kind == "rejected" else "frontend"
            run = rj.Run(f, mode, kind, "", exp)
            runs.append((f, mode))
            commands.append(command(run, bin_dir, rt.ROOT))
    write_runs(Path(out), runs, commands)
    return 0


def do_listing(fe, out):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)
    files = sorted(str(p) for d in ("tests", "doc") for e in ("*.c", "*.cpp") for p in Path(d).rglob(e))

    def one(f):
        mode = "--c23" if f.endswith(".c") else "--c++20"
        try:
            p = subprocess.run([fe, mode, "--sys_include=third_party/vlibc/include", "--cerastes_walk", f],
                               capture_output=True, timeout=600)
            rc, text = p.returncode, p.stdout + b"\n---stderr---\n" + p.stderr
        except subprocess.TimeoutExpired:
            rc, text = "TIMEOUT", b""
        (out / f.replace("/", "__")).write_bytes(f"# exit {rc}\n".encode() + text)
        return str(rc)
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        codes = list(ex.map(one, files))
    print(len(files), "files", {c: codes.count(c) for c in sorted(set(codes))})
    return 0


# ---- the comparison ----------------------------------------------------------------

def read_expected(path):
    """(step glob, test-path glob, reason); a line is `<step> <path glob>  # reason`."""
    entries = []
    for raw in Path(path).read_text().splitlines():
        line, _, reason = raw.partition("#")
        if not line.strip():
            continue
        fields = line.split()
        if len(fields) != 2:
            sys.exit(f"{path}: not `<step> <path glob>`: {raw}")
        entries.append((fields[0], fields[1], reason.strip()))
    return entries


def step0_tests():
    p = subprocess.run(["git", "-C", str(S.parents[2]), "ls-tree", "-r", "--name-only", STEP0_REV, "--", "tests", "doc"],
                       capture_output=True, text=True, check=True)
    return set(p.stdout.splitlines())


class Compare:
    def __init__(self, out, expected, roots):
        self.out = Path(out)
        self.expected = read_expected(expected)
        self.used = set()
        self.old_tests = step0_tests()
        roots = [r.rstrip("/") for r in [*roots, str(rt.ROOT), LANE, str(S.parents[2])]]
        self.subs = [(FORK.encode(), b"<R>/third_party/edg")]
        self.subs += [(r.encode(), b"<R>") for r in sorted(set(roots), key=len, reverse=True)]
        self.bad = 0
        self.wrapped = 0

    def norm(self, data):
        for a, b in self.subs:
            data = data.replace(a, b)
        return data

    def flat(self, data):
        data = self.norm(b"".join(data.split()))
        # a root that norm() had cut short, before the line break inside it was gone
        return re.sub(rb"<R>(-lane|/build/m5b/p1/[a-z0-9-]+-wt)", b"<R>", data)

    def report(self, step, old, new):
        """`old` and `new`: key -> (test path, comparable bytes)."""
        same, rows, apart, unexpected = 0, [], [], []
        for key in sorted(set(old) | set(new), key=str):
            a, b = old.get(key), new.get(key)
            if a is not None and b is not None and a[1] == b[1]:
                same += 1
                continue
            # the front end wraps its messages at a fixed width, a checkout's path in them included: the same text but for
            # white space once the roots are read as one is a difference of the path alone, counted apart
            if a is not None and b is not None and self.flat(a[1]) == self.flat(b[1]):
                same += 1
                self.wrapped += 1
                continue
            path = (b or a)[0]
            kind = "gone" if b is None else "new" if a is None else "differ"
            if a is None and path not in self.old_tests:
                apart.append(f"new-test {path} {key}")
                continue
            hit = next((i for i, (s, g, _) in enumerate(self.expected)
                        if fnmatch.fnmatchcase(step, s) and fnmatch.fnmatchcase(path, g)), None)
            if hit is None:
                unexpected.append(f"UNEXPECTED {kind} {path} {key}")
            else:
                self.used.add(hit)
                rows.append(f"expected {kind} {path} {key}  ({self.expected[hit][2]})")
        (self.out / f"compare-{step}.txt").write_text("".join(x + "\n" for x in unexpected + rows + apart))
        print(f"{step}: same {same}, expected differences {len(rows)}, new tests' entries {len(apart)}, "
              f"UNEXPECTED {len(unexpected)}" + (f" (same but for a wrapped path: {self.wrapped})" if self.wrapped else ""))
        self.wrapped = 0
        for line in unexpected[:20]:
            print("    " + line)
        self.bad += len(unexpected)

    def missing(self, step, what):
        print(f"{step}: MISSING {what}: the step did not run")
        self.bad += 1

    def vpr(self):
        def load(d):
            found = {}
            for p in d.rglob("*"):
                rel = p.relative_to(d).as_posix()
                for suffix in (".vpr.map", ".vpr"):
                    if p.is_file() and rel.endswith(suffix):
                        entry = rel[:-len(suffix)]
                        found[entry + suffix] = (entry.rsplit(".", 1)[0], self.norm(p.read_bytes()))
                        break
            return found
        self.both("vpr", TIP / "tip-vpr", self.out / "vpr", load)

    def both(self, step, a, b, load):
        for d in (a, b):
            if not d.is_dir():
                return self.missing(step, d)
        self.report(step, load(a), load(b))

    def raw(self, step, tip_name, mine):
        """One file per run, named <path with / as __>.<mode>.txt; the first line (the command) is left out."""
        def load(d):
            found = {}
            for p in d.glob("*.txt"):
                stem = p.name[:-len(".txt")].rsplit(".", 1)[0]
                body = p.read_bytes().split(b"\n", 1)[1]
                found[p.name] = (stem.replace("__", "/"), self.norm(body))
            return found
        self.both(step, TIP / tip_name, self.out / mine, load)

    def listing(self):
        def load(d):
            return {p.name: (p.name.replace("__", "/"), self.norm(p.read_bytes())) for p in d.iterdir() if p.is_file()}
        self.both("listing", TIP / "tip-list", self.out / "list", load)

    def record(self):
        def load(f):
            return {k: (k[0], self.norm("\n".join(v).encode())) for k, v in rj.by_run(rj.read_record(f)).items()}
        a, b = TIP / "tip-rejections.txt", self.out / "rejections.txt"
        if not b.is_file():
            return self.missing("record", b)
        self.report("record", load(a), load(b))

    def readings(self):
        def load(f):
            found = {}
            for line in f.read_bytes().split(b"\n"):
                if line:
                    path, mode, rest = line.split(b"\t", 2)
                    found[(path.decode(), mode.decode())] = (path.decode(), self.norm(rest))
            return found
        b = self.out / "readings.txt"
        if not b.is_file():
            return self.missing("readings", b)
        new = load(b)
        self.report("readings", load(TIP / "tip-readings.txt"), new)
        others = [f"    {p} [{m}] {v[1].decode()[:150]}" for (p, m), v in sorted(new.items())
                  if p not in self.old_tests and not v[1].startswith(b"0")]
        print(f"readings: runs of new tests that are not `0` (the same): {len(others)}; read them against their headers")
        for line in others[:30]:
            print(line)


def do_compare(out, expected, roots, with_readings):
    c = Compare(out, expected, roots)
    c.vpr()
    c.record()
    c.raw("text", "tip-rej-out", "rej-out")
    c.raw("extra", "tip-extra", "extra")
    c.listing()
    if with_readings:
        c.readings()
    for i, (s, g, why) in enumerate(c.expected):
        if i not in c.used:
            print(f"note: expected line `{s} {g}` matched no difference ({why})")
    return 1 if c.bad else 0


def main(argv):
    cmd, args = argv[0], argv[1:]
    if cmd == "record":
        return do_record(*args)
    if cmd == "texts":
        return do_texts(*args)
    if cmd == "extra":
        return do_extra(*args)
    if cmd == "listing":
        return do_listing(*args)
    if cmd == "compare":
        with_readings = os.environ.get("READINGS", "1") == "1"
        return do_compare(args[0], args[1], args[2:], with_readings)
    sys.exit(f"proof_c1.py: unknown command {cmd}")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

#!/usr/bin/env python3
"""lane_runner.py for a long batch (edg-backend-3): as lane_runner.py, but how many commands run at once is read from
DIR/maxjobs before each start (widen or narrow while it runs; 0 holds new starts), slots are taken from the highest
down, and a run's processes are its descendants (the harness puts its tools in sessions of their own).

usage: lane_runner.py --job DIR --bin NAME --timeout S --mem-gb G --slots N
Reads DIR/cmds (one command per line, "label<TAB>command" or "command"; '#' and empty lines skipped), runs each with
bash in DIR (after build/env.sh), holds one of N flock slots per run (shared by every invocation in the container),
writes DIR/out/<k>.log, DIR/table.tsv (a line per finished run) and DIR/done.
In a command: $CERASTES, $CERASTES_FE, $SELFTEST (the binaries of --bin), and `silicon FILE.vpr` (the driver's own
Silicon command line, src/driver/silicon.cpp).  A run that a time or memory limit or SIGKILL/SIGTERM ends is "not
measured", and so is every run during which the container's memory limit killed a process unless it exits 0 or 2.
A run that dies of another signal (SIGSEGV, SIGABRT ...) is "crash (signal N)": an outcome of the tool.
A new run waits while the container's anonymous memory is within 8 GB of its limit.
"""
import argparse, fcntl, os, shlex, signal, subprocess, sys, threading, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path("/work/cerastes")
SLOTS = ROOT / "build/s19-slots"
PAGE = os.sysconf("SC_PAGE_SIZE")

PREAMBLE = r'''. /work/cerastes/build/env.sh
export CERASTES=@B@/cerastes CERASTES_FE=@B@/cerastes-fe SELFTEST=@B@/cerastes-vir-selftest
silicon() {
    local f="${@: -1}" x=()
    grep -q '^predicate ' "$f" && x=(--exhaleMode=2)
    "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 16 "${x[@]}" "${@:1:$#-1}" "$f"
}
'''


def session_processes(root):
    """(pid, ppid, rss bytes) of root and of every descendant of it."""
    out = []
    known = {}
    for d in os.listdir("/proc"):
        if not d.isdigit():
            continue
        try:
            with open(f"/proc/{d}/stat", "rb") as f:
                rest = f.read().rsplit(b")", 1)[1].split()
        except OSError:
            continue
        # after the command name: state ppid pgrp session ... rss is field 24 of the file, index 21 here
        known[int(d)] = (int(rest[1]), int(rest[21]) * PAGE)
    tree = {root} if root in known else set()
    grew = True
    while grew:
        grew = False
        for pid, (ppid, _rss) in known.items():
            if pid not in tree and ppid in tree:
                tree.add(pid)
                grew = True
    return [(pid, known[pid][0], known[pid][1]) for pid in tree]


def stop_session(sid):
    if sid <= 1 or sid == os.getpid():
        return
    seen = set()
    for sig in (signal.SIGSTOP, signal.SIGKILL):
        for _ in range(2):
            seen.update(pid for pid, _ppid, _rss in session_processes(sid))
            for pid in sorted(seen):
                if pid > 1 and pid != os.getpid():
                    try:
                        os.kill(pid, sig)
                    except OSError:
                        pass
            time.sleep(0.2)


def take_slot(n):
    SLOTS.mkdir(parents=True, exist_ok=True)
    while True:
        for k in reversed(range(n)):
            f = open(SLOTS / f"slot{k}", "w")
            try:
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
                return f
            except OSError:
                f.close()
        time.sleep(1)


def cgroup_field(name, key):
    try:
        for l in (Path("/sys/fs/cgroup") / name).read_text().splitlines():
            if l.split()[0] == key:
                return int(l.split()[1])
    except (OSError, ValueError, IndexError):
        pass
    return 0


def wait_for_memory():
    try:
        limit = int(Path("/sys/fs/cgroup/memory.max").read_text())
    except (OSError, ValueError):
        return
    while cgroup_field("memory.stat", "anon") > limit - 8 * 2**30:
        time.sleep(2)


def summary(text):
    """The line that says most: the verdict or the first error."""
    lines = [l.strip() for l in text.splitlines() if l.strip()]
    for key in ("error:", "rror]", "Silicon finished", "Silicon found", "verified", "Exception", "FAIL", "PASS"):
        for l in lines:
            if key in l:
                return l.replace("\t", " ")[:300]
    return (lines[-1] if lines else "").replace("\t", " ")[:300]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--job", required=True)
    ap.add_argument("--bin", default="base")
    ap.add_argument("--timeout", type=int, default=900)
    ap.add_argument("--mem-gb", type=float, default=10.0)
    ap.add_argument("--slots", type=int, default=4)
    a = ap.parse_args()
    job = Path(a.job)
    bindir = ROOT / "build/s19-bin" / a.bin
    if not (bindir / "cerastes").exists():
        sys.exit(f"no binaries {bindir}")
    runs = []
    for line in (job / "cmds").read_text().splitlines():
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        label, tab, cmd = line.partition("\t")
        if not tab:
            label, cmd = str(len(runs) + 1), line
        runs.append((len(runs) + 1, label, cmd))
    (job / "out").mkdir(exist_ok=True)
    lock = threading.Lock()
    table = job / "table.tsv"
    table.write_text("n\tlabel\toutcome\tseconds\tpeak_MB\tsummary\tcommand\n")

    active = [0]

    def maxjobs():
        try:
            return max(0, int((job / "maxjobs").read_text()))
        except (OSError, ValueError):
            return a.slots

    def one(run):
        k, label, cmd = run
        while True:
            with lock:
                if active[0] < maxjobs():
                    active[0] += 1
                    break
            time.sleep(2)
        try:
            run_one(k, label, cmd)
        finally:
            with lock:
                active[0] -= 1

    def run_one(k, label, cmd):
        slot = take_slot(max(a.slots, maxjobs()))
        wait_for_memory()
        ooms = cgroup_field("memory.events", "oom_kill")
        log = job / "out" / f"{k}.log"
        peak, killed = 0, None
        start = time.time()
        with open(log, "w") as f:
            f.write(f"# {cmd}\n")
            f.flush()
            script = PREAMBLE.replace("@B@", shlex.quote(str(bindir))) + cmd + "\n"
            p = subprocess.Popen(["bash", "-c", script], cwd=job, stdout=f, stderr=subprocess.STDOUT,
                                 stdin=subprocess.DEVNULL, start_new_session=True)
            while p.poll() is None:
                time.sleep(0.25)
                rss = sum(r for _p, _g, r in session_processes(p.pid))
                peak = max(peak, rss)
                if time.time() - start > a.timeout:
                    killed = "time limit"
                elif rss > a.mem_gb * 2**30:
                    killed = "memory"
                if killed:
                    stop_session(p.pid)
                    p.wait()
        secs = time.time() - start
        slot.close()
        text = log.read_text(errors="replace")
        body = text.split("\n", 1)[1] if "\n" in text else ""
        rc = p.returncode
        if killed:
            outcome = f"not measured ({killed})"
        elif "did not finish within" in body:
            outcome = "not measured (--timeout)"
        elif "OutOfMemoryError" in body:
            outcome = "not measured (memory)"
        elif cgroup_field("memory.events", "oom_kill") > ooms and rc not in (0, 2):
            outcome = f"not measured (container memory, exit {rc})"
        elif rc in (-9, -15, 137, 143) or "killed by a signal" in body:
            outcome = f"not measured (signal, exit {rc})"
        elif rc < 0 or 128 < rc < 160:
            outcome = f"crash (signal {-rc if rc < 0 else rc - 128})"
        else:
            outcome = f"exit {rc}"
        with lock:
            with open(table, "a") as f:
                f.write(f"{k}\t{label}\t{outcome}\t{secs:.0f}\t{peak // 2**20}\t{summary(body)}\t{cmd}\n")

    with ThreadPoolExecutor(max(a.slots, 8)) as ex:
        list(ex.map(one, runs))
    (job / "done").write_text(f"{len(runs)} runs\n")


if __name__ == "__main__":
    main()

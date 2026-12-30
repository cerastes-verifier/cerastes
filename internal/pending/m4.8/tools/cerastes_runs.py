#!/usr/bin/env python3
"""cerastes (the frozen base) on the 26 ports and their twins, each mode the file lists.

    cerastes_runs.py list            the runs, and which have a result
    cerastes_runs.py run [-j 2]      the missing ones; results in lane-v/cerastes/, resumable

Each run goes through memrun. A second run of this session's Silicon starts only when fewer than two
of the session's Silicon processes are alive (the plan's limit of two).
"""
import concurrent.futures
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
S = os.path.dirname(HERE)
W = os.path.abspath(os.path.join(S, "..", "..", ".."))
MEMRUN = os.path.join(S, "tools", "memrun")
ENV = os.path.join(S, "base-wt", "build", "env.sh")
OUT = os.path.join(HERE, "cerastes")
MINE = []


def files():
    ports = os.path.join(W, "tests", "memory", "verifast")
    for name in sorted(os.listdir(ports)):
        if name.endswith(".c"):
            yield os.path.join(ports, name)
    for line in open(os.path.join(HERE, "twins.lst")).read().split():
        yield line


def header(path, key):
    found = []
    for line in open(path):
        if line.strip() and not line.startswith("//"):
            break
        m = re.match(r"//\s*%s:\s*(.*?)\s*$" % key, line)
        if m:
            found.append(m.group(1))
    return found


def runs():
    for path in files():
        for mode in [m.strip() for m in ",".join(header(path, "mode")).split(",") if m.strip()]:
            tag = os.path.relpath(path, os.path.join(W, "tests")).replace("/", "_")
            yield path, mode, os.path.join(OUT, "%s.%s.txt" % (tag, mode))


def session_silicon():
    """The live Silicon processes of this worktree."""
    count = 0
    for pid in os.listdir("/proc"):
        if not pid.isdigit():
            continue
        try:
            argv = open("/proc/%s/cmdline" % pid, "rb").read().split(b"\0")
        except OSError:
            continue
        if argv and argv[0].endswith(b"java") and any(
                a.startswith(W.encode() + b"/") and a.endswith(b"silicon.jar") for a in argv):
            count += 1
    return count


def one(item):
    path, mode, result = item
    options = header(path, "verify-options")
    extra = options[0].split() if options else []
    limit = header(path, "timeout")
    if limit:
        extra.append("--timeout=%s" % limit[0])
    while MINE and session_silicon() >= 2:
        time.sleep(3)
    MINE.append(result)
    command = " ".join(['. "%s";' % ENV, 'exec "%s"' % MEMRUN, "timeout", "900",
                        '"$CERASTES_VERIFY"', "verify", '"%s"' % os.path.relpath(path, W),
                        "--std=%s" % mode] + extra)
    started = time.time()
    done = subprocess.run(["bash", "-c", command], cwd=W, capture_output=True, text=True)
    MINE.remove(result)
    with open(result + ".part", "w") as f:
        f.write("exit %d\nseconds %.0f\n%s%s" % (done.returncode, time.time() - started,
                                                 done.stdout, done.stderr))
    os.replace(result + ".part", result)
    return result, done.returncode, time.time() - started


def main():
    os.makedirs(OUT, exist_ok=True)
    everything = list(runs())
    missing = [r for r in everything if not os.path.exists(r[2])]
    if sys.argv[1:2] != ["run"]:
        print(len(everything), "runs,", len(missing), "missing")
        return
    jobs = int(sys.argv[3]) if sys.argv[2:3] == ["-j"] else 2
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for result, code, seconds in pool.map(one, missing):
            print(os.path.basename(result), "exit", code, "%.0fs" % seconds, flush=True)


if __name__ == "__main__":
    main()

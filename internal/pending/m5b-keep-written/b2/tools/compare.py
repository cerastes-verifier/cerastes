# compare.py <base name> <new name>: regeneration, rejection record and rejection texts of two proofs (S/proof/<name>), over the same tests.
# A checkout's path is read as one word.  Every difference is listed with its test.
import re, sys
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2")
W = str(S.parents[2])
BASE = S / "proof" / sys.argv[1]
NEW = S / "proof" / sys.argv[2]
ROOTS = re.compile(re.escape(W.encode()) + rb"(/build/m5b-keep-written/b2/[a-z0-9-]+)?")


def norm(data):
    return ROOTS.sub(b"<R>", data)


def flat(data):
    return norm(b"".join(data.split()))


def files(d, body=lambda b: b):
    return {p.relative_to(d).as_posix(): body(p.read_bytes()) for p in d.rglob("*") if p.is_file()}


def report(what, old, new):
    both = old.keys() & new.keys()
    differ = sorted(k for k in both if norm(old[k]) != norm(new[k]))
    wrapped = [k for k in differ if flat(old[k]) == flat(new[k])]
    differ = [k for k in differ if k not in wrapped]
    print(f"{what}: both {len(both)}, differ {len(differ)}, only baseline {len(old.keys() - new.keys())}, only new {len(new.keys() - old.keys())}, same but for a wrapped path {len(wrapped)}")
    for title, keys in (("differ", differ), ("only baseline", sorted(old.keys() - new.keys())), ("only new", sorted(new.keys() - old.keys()))):
        for k in keys[:60]:
            print(f"  {title}: {k}")


def record(p):
    out = {}
    for ln in p.read_bytes().split(b"\n"):
        if ln:
            f = ln.split(b"\t")
            out.setdefault((f[0].decode(), f[1].decode()), []).append(norm(b"\t".join(f[2:])))
    return {k: b"\n".join(v) for k, v in out.items()}


report("vpr", files(BASE / "vpr"), files(NEW / "vpr"))
report("vpr-err", files(BASE / "vpr-err"), files(NEW / "vpr-err") if (NEW / "vpr-err").is_dir() else {})
a, b = record(BASE / "rejections.txt"), record(NEW / "rejections.txt")
report("record", {f"{k[0]} [{k[1]}]": v for k, v in a.items()}, {f"{k[0]} [{k[1]}]": v for k, v in b.items()})
first_line = lambda x: x.split(b"\n", 1)[1]
report("texts", files(BASE / "rej-out", first_line), files(NEW / "rej-out", first_line))

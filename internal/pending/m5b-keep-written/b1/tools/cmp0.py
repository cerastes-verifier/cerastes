#!/usr/bin/env python3
"""cmp0.py <step>...: base against tip (S/step0/{base,tip}/<step>), checkout paths and temporary names normalized, the front
end's line wrapping ignored when nothing else differs.  Writes S/step0/diff-<step>.txt (one line per differing key)."""
import re
import sys
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1")
F = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork"
W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written"
ROOTS = [(F.encode(), b"<R>/third_party/edg")]
ROOTS.append((f"{S}/tip-wt/third_party".encode(), b"<R>/third_party"))
for wt in ("base-wt", "tip-wt"):
    ROOTS.append((f"{S}/{wt}".encode(), b"<R>"))
for b in ("base", "tip", "base-probe", "tip-probe"):
    ROOTS.append((f"{S}/frozen/{b}".encode(), b"<BIN>"))
    ROOTS.append((f"{S}/step0/bin/{b}".encode(), b"<BIN>"))
for b in ("base", "tip"):
    ROOTS.insert(0, (f"{S}/step0/{b}".encode(), b"<OUT>"))
ROOTS.append((W.encode(), b"<R>"))


def norm(data):
    for a, b in ROOTS:
        data = data.replace(a, b)
    data = re.sub(rb"/tmp/cerastes[A-Za-z0-9_.-]*", b"/tmp/X", data)
    data = data.replace(b"override/", b"")
    return data


def flat(data):
    return re.sub(rb"<R>(-lane|/build/m5b-keep-written/b1/[a-z0-9-]+-wt)", b"<R>", norm(b"".join(data.split())))


def load(d, drop_first):
    found = {}
    for p in sorted(d.rglob("*")):
        if not p.is_file() or p.name in ("MANIFEST", ".regen.lock"):
            continue
        body = p.read_bytes()
        if drop_first and body.startswith(b"# "):
            body = body.split(b"\n", 1)[1]
        found[p.relative_to(d).as_posix()] = body
    return found


def run(step):
    a, b = S / "step0/base" / step, S / "step0/tip" / step
    if not a.is_dir() or not b.is_dir():
        print(f"{step}: MISSING {a if not a.is_dir() else b}")
        return
    A, B = load(a, True), load(b, True)
    lines, same, wrapped = [], 0, 0
    for k in sorted(set(A) | set(B)):
        if k not in A:
            lines.append(f"only-tip {k}")
        elif k not in B:
            lines.append(f"only-base {k}")
        elif norm(A[k]) == norm(B[k]):
            same += 1
        elif flat(A[k]) == flat(B[k]):
            same += 1
            wrapped += 1
        else:
            lines.append(f"differ {k}")
    (S / f"step0/diff-{step}.txt").write_text("".join(x + "\n" for x in lines))
    print(f"{step}: {len(A)} vs {len(B)}; same {same} (but for wrapping {wrapped}), differ/only {len(lines)}")


if __name__ == "__main__":
    for s in sys.argv[1:]:
        run(s)

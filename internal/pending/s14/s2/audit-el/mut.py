from h import *
import random, multiprocessing as mp
import lint_mutate as lm
files = [f for f in open(A/"block-files.txt").read().split() ]
random.seed(7); random.shuffle(files); files = files[:60]
def one(f):
    t, m = load(f); L = t.split("\n"); n = 0; bad = []
    for x in lm.generate(L, lm.RETURN_UNFOLD_CLASSES, "contracts", m):
        n += 1
        if not lint(*lm.apply(L, m, x)): bad.append((f, x.cls, x.line, x.desc))
    # own: raw variants of each run
    full = list(range(1, len(L)+1))
    for i, l in enumerate(L, 1):
        g = re.match(r"^ *if \(\(\((p_\w+|res) != null\) && \(perm\(loc\(member", l)
        if not g: continue
        x = g.group(1); blk = [i, i+1, i+2]
        for tag, at in (("up1", i-2), ("down1", i+3), ("down2", i+4)):
            o = []
            for k in full:
                if k in blk: continue
                o.append(k)
                if k == at: o += blk
            n += 1
            if not lint(*permute(t, m, o)): bad.append((f, tag, i, L[i-2][:120]))
        for tag, extra in (("assume between", ["    assume false"]), ("inhale after unfold", [f"    inhale {L[i].strip()[7:]}"]), ("exhale after unfold", [f"    exhale {L[i].strip()[7:]}"])):
            o = []
            for k in full:
                o.append(k)
                if k == i+1: o += extra
            n += 1
            if not lint(*permute(t, m, o)): bad.append((f, tag, i))
    return f, n, bad
if __name__ == "__main__":
    with mp.Pool(6) as p:
        tot = 0
        for f, n, bad in p.imap_unordered(one, files):
            tot += n
            for b in bad: print("CLEAN", b)
        print("mutants", tot, "files", len(files))

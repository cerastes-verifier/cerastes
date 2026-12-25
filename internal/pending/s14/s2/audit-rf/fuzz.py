#!/usr/bin/env python3
# fuzz.py N SEED OUTDIR: programs of 6 functions with random clauses; writes f<k>.c and f<k>.json (the ASTs)
import sys, random, json, pathlib
N, SEED, OUT = int(sys.argv[1]), int(sys.argv[2]), pathlib.Path(sys.argv[3])
OUT.mkdir(parents=True, exist_ok=True)
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2')
src = (S / 'audit-f/p/k1.c').read_text()
head = src[:src.index('int f(struct node *h)')]
R = random.Random(SEED)
G = ['g']            # nodes_count(n)
def lit(v): return ['c', v]
def gint(): return R.choice([['v', 'i'], ['v', 'k'], ['-', ['v', 'k'], ['c', 0]] ])
def gbool(): return R.choice([['==', ['v', 'i'], lit(R.choice([0, 1, 2]))], ['>', ['v', 'k'], lit(3)], ['<', ['v', 'i'], ['v', 'k']], ['!', ['==', ['v', 'k'], lit(5)]]])
def hint(d, whole):       # an int term that holds a getter
    g = ['w'] if whole and R.random() < .35 else G
    if d <= 0: return g
    r = R.random()
    if r < .18: return g
    if r < .50:
        a, b = hint(d - 1, whole), R.choice([gint(), lit(R.choice([1, 2, 7])), hint(d - 1, whole)])
        op = R.choice(['+', '-', '*'])
        return [op, a, b] if R.random() < .6 else [op, b, a]
    if r < .66:
        op = R.choice(['/', '%'])
        return R.choice([[op, lit(R.choice([10, 100])), hint(d - 1, whole)], [op, hint(d - 1, whole), lit(R.choice([2, 3]))], [op, hint(d - 1, whole), hint(d - 1, whole)]])
    if r < .74: return R.choice([['<<', hint(d - 1, whole), lit(R.choice([1, 3]))], ['>>', hint(d - 1, whole), lit(2)], ['<<', lit(1), hint(d - 1, whole)]])
    if r < .80: return ['neg', hint(d - 1, whole)]
    if r < .86: return ['short', hint(d - 1, whole)]
    return ['?', R.choice([gbool(), hbool(d - 1, whole)]), hint(d - 1, whole), R.choice([gint(), lit(3), hint(d - 1, whole)])]
def hbool(d, whole):      # a bool that holds a getter
    r = R.random()
    if d <= 0 or r < .25:
        a, b = hint(max(d - 1, 0) if r > .05 else 1, whole), R.choice([gint(), lit(R.choice([0, 1, 4])), hint(max(d - 1, 0), whole)])
        op = R.choice(['<', '<=', '>', '>=', '==', '!='])
        return [op, a, b] if R.random() < .7 else [op, b, a]
    if r < .72:
        op = R.choice(['&&', '||'])
        o = lambda: R.choice([gbool(), hbool(d - 1, whole)])
        a, b = o(), o()
        if not (holds(a) or holds(b)): b = hbool(d - 1, whole)
        return [op, a, b]
    if r < .82: return ['!', hbool(d - 1, whole)]
    o = lambda: R.choice([gbool(), hbool(d - 1, whole), hbool(d - 1, whole), ['t'], ['f']])
    c, a, b = o(), o(), o()
    while c[0] in 'tf': c = o()
    if not (holds(c) or holds(a) or holds(b)): b = hbool(d - 1, whole)
    return ['?', c, a, b]
def holds(e): return e[0] in ('g', 'w') or any(isinstance(x, list) and holds(x) for x in e[1:])
def size(e): return 1 + sum(size(x) for x in e[1:] if isinstance(x, list))
def c(e):
    k = e[0]
    if k == 'g': return 'nodes_count(n)'
    if k == 'w': return 'cerastes_whole(nodes_count(n))'
    if k == 'v': return e[1]
    if k == 'c': return str(e[1])
    if k == 't': return 'true'
    if k == 'f': return 'false'
    if k == '!': return f'(!{c(e[1])})'
    if k == 'neg': return f'(-{c(e[1])})'
    if k == 'short': return f'((short){c(e[1])})'
    if k == '?': return f'({c(e[1])} ? {c(e[2])} : {c(e[3])})'
    return f'({c(e[1])} {k} {c(e[2])})'
def pick(whole):
    while True:
        e = hbool(R.choice([3, 4, 5]), whole)
        if 6 <= size(e) <= 60: return e
FUN = '''int f%d(struct node *h, int k)
    CERASTES_REQUIRES(nodes(h) && 0 <= k && k <= 1000)
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(%s, %s)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
'''
if __name__ == '__main__':
    for f in range(N):
        fs, text = [], head
        for j in range(6):
            a, b = pick(False), pick(True)
            fs.append([a, b]); text += FUN % (j, c(a), c(b))
        (OUT / f'f{f}.c').write_text(text); (OUT / f'f{f}.json').write_text(json.dumps(fs))

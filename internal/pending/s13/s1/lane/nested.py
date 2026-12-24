"""Nested rows of item 17's blocks: line -> (kind, level, where); and the mutation lane restricted to them (viper_mutate's own functions)."""
import sys,re,collections
from pathlib import Path
D=Path(__file__).resolve().parent
W=D.parents[3]
sys.path.insert(0,str(W/'scripts'))
import viper_mutate as vm
import kinds_c as kinds
HEAD=re.compile(r"^(\s*)if \(\(\(\(\(.*\(perm\(PL_.*\) < write\)\) \{$")
ROOT=re.compile(r"^(\s*)if \(perm\(PL_.*\) < write\) \{$")
def blocks(lines):
    """line number (1-based) -> nesting level of the innermost nested block holding it (2 = first nested)."""
    out={}
    stack=[]
    for n,l in enumerate(lines,1):
        if stack and l==stack[-1]+'}':
            stack.pop(); continue
        m=HEAD.match(l)
        if m:
            stack.append(m.group(1)); continue
        if stack: out[n]=len(stack)+1
    return out
def where(msgs):
    s=' '.join(msgs)
    if 'iteration of this loop ends' in s: return 'edge'
    if 'this loop begins' in s or "loop's invariant" in s: return 'entry'
    if 'calls `' in s: return 'call'
    if 'return' in s: return 'return'
    return 'other:'+s[:60]
def info(case):
    lv=blocks(case.lines)
    msgs=collections.defaultdict(list)
    for l in case.map_text.split('\n'):
        p=l.split('\t')
        if len(p)>6: msgs[int(p[0])].append(p[6])
    out={}
    for n,level in lv.items():
        t=case.lines[n-1].strip()
        k=kinds.kind(t)
        if k: out[n]=(k,level,where(msgs[n]))
    return out
def tests():
    return sorted((W/'tests/memory/negative').glob('own_deep_*.c'))+sorted((W/'tests/long/memory/negative').glob('own_deep_*.c'))

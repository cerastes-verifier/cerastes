import re,sys,os
V='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/vpr/'
H='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/il-analyst-l/hand/'
def method(s,name):
    m=re.search(r'^method '+re.escape(name)+r'\(.*?(?=^method |^// |^function |^predicate |\Z)',s,re.M|re.S)
    assert m, name
    return m.start(),m.end()
def edit(s,name,fn):
    a,b=method(s,name)
    return s[:a]+fn(s[a:b])+s[b:]
def cells(base,k):  # leaf cell term
    return f'loc(member({base}, {k}), 0)'
def freeze(base,k):
    c=cells(base,k)
    return (f'  assert !((perm({c}.v_int) != write) || (perm({c}.d_int) != write))\n'
            f'  exhale acc({c}.v_int, write / 2) && acc({c}.d_int, write / 2)\n')
def half_exit(text,base,k):
    c=cells(base,k)
    text=text.replace(f'assert !((perm({c}.v_int) != write) || (perm({c}.d_int) != write))\n  assert !(',
                      f'assert !((perm({c}.v_int) != write / 2) || (perm({c}.d_int) != write / 2))\n  assert !(')
    # exit exhale
    text=text.replace(f'acc({c}.v_int) && acc({c}.d_int)',f'acc({c}.v_int, write / 2) && acc({c}.d_int, write / 2)')
    return text
def after(text,anchor,add,count=1):
    assert text.count(anchor)>=count, anchor
    i=text.index(anchor)+len(anchor)
    return text[:i]+add+text[i:]
def save(n,s):
    open(H+n+'.vpr','w').write(s)

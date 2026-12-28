import sys; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
exec(open('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l/mk_tpe.py').read().split('def group')[0].split("K = 'loc(GB_K__0(), 0)'")[1])
K = 'loc(GB_K__0(), 0)'
def args(line, callee):
    i = line.index('(', line.index(':= ' + callee)) + 1
    d = 0; cur = ''; out = []
    for c in line[i:]:
        if c == '(': d += 1
        if c == ')':
            if d == 0: break
            d -= 1
        if c == ',' and d == 0: out.append(cur.strip()); cur = ''; continue
        cur += c
    out.append(cur.strip()); return out
def mapped(t, m, callee, cond_extra=None):
    b = method(t, m); out = []
    for line in b.split('\n'):
        if (':= ' + callee) in line:
            a = args(line, callee); p, amt = a[0], a[1]
            add = '((block_of(%s) == block_of(%s)) ? (write / 2) : none)' % (p, K)
            out.append('  assert perm(%s.v_int) >= ((%s) + %s)' % (p, amt, add))
            out.append('  assert perm(%s.d_int) >= ((%s) + %s)' % (p, amt, add))
            out.append('  assert perm(lvloc(block_of(%s)).lv) >= ((%s) + %s)' % (p, amt, add))
        out.append(line)
    return put(t, m, '\n'.join(out))
t = load('tp_f')
t = inm(t, 'program_start', '(loc(GB_gp__3(), 0).v_ptr_int == loc(GB_g__1(), 0))', '(loc(GB_gp__3(), 0).v_ptr_int == %s)' % K)
save('pf0', t)
save('pf1', mapped(t, 'f_main__', 'f_rd'))

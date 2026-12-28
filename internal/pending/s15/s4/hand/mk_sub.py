import sys; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
K = 'loc(GB_K__0(), 0)'
def subtract(t, m, X):
    # in method m, every amount taken from perm(..) of the lent cell X counts the group's share off it
    S = '((block_of(%s) == block_of(%s)) ? (write / 2) : none)' % (X, K)
    pats = ['perm(%s.v_int)' % X, 'perm(%s.d_int)' % X, 'perm(lvloc(block_of(%s)).lv)' % X]
    out = []
    for line in method(t, m).split('\n'):
        heads = [h for h in pats if line.startswith('  assert %s >= ' % h)]
        head = ''
        if heads:
            head = '  assert %s >= ' % heads[0]; line = line[len(head):]
        for p in pats:
            line = line.replace(p, '(%s - %s)' % (p, S))
        out.append(head + line)
    return put(t, m, '\n'.join(out))
save('pg_sub', subtract(load('tp_g'), 'f_k__', 'loc(GB_gp__2(), 0).v_ptr_int'))
save('pe_sub', subtract(load('pe0'), 'f_main__2', 'loc(GB_gp__3(), 0).v_ptr_int'))

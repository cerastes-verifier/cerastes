import sys, re; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
K = 'loc(GB_K__0(), 0)'
def args_of(line):
    i = line.index('(', line.index('f_h__1')) + 1
    d = 0; cur = ''; out = []
    for c in line[i:]:
        if c == '(': d += 1
        if c == ')':
            if d == 0: break
            d -= 1
        if c == ',' and d == 0: out.append(cur.strip()); cur = ''; continue
        cur += c
    out.append(cur.strip()); return out
def group(src, m, kind):
    return list(dict.fromkeys(l for l in method(src, m).split('\n') if l.startswith('  %s ' % kind) and 'GB_K__0()' in l and 'len(GB_K' not in l and 'v_ptr_int' not in l))
def add_group(src, m, req, ens):
    b = method(src, m)
    b = rep(b, '  requires (none < amt_0) && (amt_0 < write)\n', '\n'.join(req) + '\n  requires (none < amt_0) && (amt_0 < write)\n')
    b = rep(b, '  decreases\n{', '\n'.join(ens) + '\n  decreases\n{')
    return put(src, m, b)
def build(name, gpval, mapped):
    t = load(name.split(':')[0])
    g = 'loc(GB_g__1(), 0)'
    t = inm(t, 'program_start', '(loc(GB_gp__3(), 0).v_ptr_int == %s)' % g, '(loc(GB_gp__3(), 0).v_ptr_int == %s)' % gpval)
    req = group(t, 'f_use_K__0', 'requires'); ens = group(t, 'f_use_K__0', 'ensures')
    t = add_group(t, 'f_h__1', req, ens)
    # holder-call rows of the form main's rows before use_K would take
    holder = ['  assert ' + l[len('  requires '):] for l in req if 'forall' in l and 'acc(' in l] + ['  assert perm(lvloc(GB_K__0()).lv) >= (write / 2)']
    b = method(t, 'f_main__2'); out = []
    for line in b.split('\n'):
        if 'f_h__1(' in line and ':= f_h__1' in line:
            a0, a1 = args_of(line)
            out.extend(holder)
            if mapped:
                p = 'loc(GB_gp__3(), 0).v_ptr_int'
                add = '((block_of(%s) == block_of(%s)) ? (write / 2) : none)' % (p, K)
                out.append('  assert perm(%s.v_int) >= ((%s) + %s)' % (p, a1, add))
                out.append('  assert perm(%s.d_int) >= ((%s) + %s)' % (p, a1, add))
                out.append('  assert perm(lvloc(block_of(%s)).lv) >= ((%s) + %s)' % (p, a1, add))
        out.append(line)
    return put(t, 'f_main__2', '\n'.join(out))
save('pe0', build('tp_e', K, False))
save('pe1', build('tp_e', K, True))
save('pe2_g', build('tp_e', 'loc(GB_g__1(), 0)', False))  # the stand-in: gp points outside K, group held: must verify
save('pe3_g_mapped', build('tp_e', 'loc(GB_g__1(), 0)', True))

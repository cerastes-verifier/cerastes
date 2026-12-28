# helpers over an emitted .vpr: text of a method, replacing inside it, the header (requires/ensures) of a method
D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l/out'
def load(n): return open('%s/%s.vpr' % (D, n)).read()
def save(n, t): open('%s/%s.vpr' % (D, n), 'w').write(t)
def span(t, m):
    i = t.index('\nmethod %s' % m) + 1
    j = t.find('\n}\n', i); k = t.find('\nmethod ', i + 1)
    if j < 0 or (0 <= k < j): j = k
    else: j += 3
    return i, j
def method(t, m):
    i, j = span(t, m); return t[i:j]
def put(t, m, body):
    i, j = span(t, m); return t[:i] + body + t[j:]
def rep(t, old, new, n=1):
    assert t.count(old) == n, (old[:80], t.count(old), n)
    return t.replace(old, new)
def inm(t, m, old, new, n=1):
    return put(t, m, rep(method(t, m), old, new, n))
def rows(t, m, kind, pat):
    """the requires/ensures lines of method m containing pat"""
    return [l for l in method(t, m).split('\n') if l.startswith('  %s ' % kind) and pat in l]

K0 = 'loc(GB_K__0(), 0)'
def krows(t, m, kind):
    """the block's group rows (all GB_K lines but the length facts and pointer-value rows) of method m"""
    return list(dict.fromkeys(l for l in method(t, m).split('\n') if l.startswith('  %s ' % kind) and 'GB_K__0()' in l
                              and 'len(GB_K' not in l and 'v_ptr_int' not in l))
def hold(t, m, src):
    """give method m the group of src's requires and ensures (the holder of Part P)"""
    req = krows(t, src, 'requires'); ens = krows(t, src, 'ensures')
    assert req and ens, (src, len(req), len(ens))
    lines = method(t, m).split('\n')
    i = next(i for i, l in enumerate(lines) if l.startswith('  requires '))
    lines[i + 1:i + 1] = req
    j = next(i for i, l in enumerate(lines) if l.startswith('  decreases'))
    lines[j:j] = ens
    return put(t, m, '\n'.join(lines))
def gpK(t, gp, stand):
    return inm(t, 'program_start', '(loc(%s(), 0).v_ptr_int == %s)' % (gp, stand), '(loc(%s(), 0).v_ptr_int == %s)' % (gp, K0))

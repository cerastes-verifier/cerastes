import sys, re; sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l')
from vprlib import *
def only(t, keep):
    for n in ('zero_before','zero_after','clobber_nul','zero_at_p','array_store'):
        if n in keep: continue
        i = t.index('method f_%s__' % n); j = t.index('\n}\n', i) + 3; t = t[:i] + t[j:]
    return t
def droprow(t, m, pat):
    lines = method(t, m).split('\n'); hit = [i for i, l in enumerate(lines) if re.search(pat, l)]
    assert hit, pat
    del lines[hit[-1]]
    return put(t, m, '\n'.join(lines))
e0 = load('e0')
a = only(e0, ['clobber_nul'])
save('r_term_ok', a)
save('r_term_drop', droprow(a, 'f_clobber_nul__', r'^\s*assert loc\(block_of\(t__12\), offset_of\(t__12\) \+ t__11\)\.v_schar == 0$'))
b = only(e0, ['zero_at_p'])
save('r_nz_ok', b)
save('r_nz_drop', droprow(b, 'f_zero_at_p__', r'^\s*assert forall .*offset_of\(t__6\) \+ t__5\)\)\) ==> \(loc\(block_of\(t__6\), k\)\.v_schar != 0\)$'))
# Part P: program_start without gp's value row
t = load('pa0')
save('r_val_drop', inm(t, 'program_start', ' && (loc(GB_gp__2(), 0).v_ptr_int == loc(GB_K__0(), 0))', ''))

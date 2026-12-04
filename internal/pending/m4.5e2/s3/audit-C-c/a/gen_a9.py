#!/usr/bin/env python3
# audit C-c A.2: a quantifier at an offset in a LOOP INVARIANT: one function per file (a9_<name>.c); W-marked lines must fail
import os
D = os.path.dirname(os.path.abspath(__file__))
H = '''// audit C-c A.2: a quantifier at an offset in a loop invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
'''
def loc(name, init, inv, body, w):
    return (f'int {name}(void) {{ int a[4] = {init}; int i = 0;\n'
            f'  CERASTES_INVARIANT(0 <= i && i <= 3 && {inv}){" /*W*/" if w else ""}\n'
            f'  CERASTES_DECREASES(3 - i) while (i < 3) {{ {body} i++; }}\n  return a[0]; }}\n')
def par(name, req, inv, body, w, atom='cerastes_owns_range(p, n)', ptype='int *'):
    return (f'int {name}({ptype}p, int n) CERASTES_REQUIRES({atom} && 3 <= n && n <= 100 && {req}) CERASTES_ENSURES(r, {atom})\n'
            f'{{ int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= n && {inv}){" /*W*/" if w else ""}\n'
            f'  CERASTES_DECREASES(n - i) while (i < n) {{ {body} i++; }}\n  return 0; }}\n')
P = {
 'l_ok': loc('f', '{-1, 2, 3, 4}', 'cerastes_forall(nonneg, a + 1, 3)', '', False),
 'l_w0_ok': loc('f', '{-1, 2, 3, 4}', 'cerastes_forall(nonneg, a + 1, 3)', 'a[0] = -5;', False),
 'l_w1': loc('f', '{-1, 2, 3, 4}', 'cerastes_forall(nonneg, a + 1, 3)', 'a[1] = -5;', True),
 'l_w3': loc('f', '{-1, 2, 3, 4}', 'cerastes_forall(nonneg, &a[1], 3)', 'a[3] = -5;', True),
 'l_entry': loc('f', '{1, 2, 3, -4}', 'cerastes_forall(nonneg, a + 1, 3)', '', True),
 'l_past': loc('f', '{1, 2, 3, 4}', 'cerastes_forall(nonneg, a + 2, 3)', '', True),
 'l_two_ok': loc('f', '{9, 1, 2, 3}', 'cerastes_forall(le2, a + 1, a + 2, 2)', 'a[0] = 0;', False),
 'l_two_w': loc('f', '{9, 1, 2, 3}', 'cerastes_forall(le2, a + 1, a + 2, 2)', 'a[2] = 0;', True),
 'l_two_entry': loc('f', '{0, 1, 3, 2}', 'cerastes_forall(le2, a + 1, a + 2, 2)', '', True),
 'p_ok': par('f', 'cerastes_forall(nonneg, p + 1, n - 1)', 'cerastes_forall(nonneg, p + 1, n - 1)', 'p[0] = -1;', False),
 'p_w1': par('f', 'cerastes_forall(nonneg, p + 1, n - 1)', 'cerastes_forall(nonneg, p + 1, n - 1)', 'p[1] = -1;', True),
 'p_wlast': par('f', 'cerastes_forall(nonneg, p + 1, n - 1)', 'cerastes_forall(nonneg, p + 1, n - 1)', 'p[n - 1] = -1;', True),
 'p_nofact': par('f', 'cerastes_forall(nonneg, p + 2, n - 2)', 'cerastes_forall(nonneg, p + 1, n - 1)', '', True),
 'p_frame_below': par('f', 'p[1] == 1', 'cerastes_forall(nonneg, p, n)', '', True, 'cerastes_reads_range(p + 1, n)', 'const int *'),
 'p_frame_past': par('f', 'p[1] == 1', 'cerastes_forall(nonneg, p + 2, n)', '', True, 'cerastes_reads_range(p + 1, n)', 'const int *'),
 'p_frame_ok': par('f', 'cerastes_forall(nonneg, p + 1, n)', 'cerastes_forall(nonneg, p + 1, n) && cerastes_forall(nonneg, p + 2, n - 1)', '', False, 'cerastes_reads_range(p + 1, n)', 'const int *'),
}
for k, v in P.items():
    open(os.path.join(D, f'a9_{k}.c'), 'w').write(H + v)
print(len(P))

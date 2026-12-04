#!/usr/bin/env python3
# audit C-c A.4 (question 510): one file per check/invariant over a global or static array plus a constant; name c1_<k>_<ok|w>.c
import os
D = os.path.dirname(os.path.abspath(__file__))
H = '''// audit C-c A.4: question 510: a global or `static` array plus a constant as the argument, in a check or an invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
static int g[4] = {-1, 2, 3, 4};
int h[4] = {1, 2, 3, -4};
int s2[4] = {9, 1, 3, 2};
'''
checks = [
 ('ok', 'CERASTES_CHECK(cerastes_forall(nonneg, g + 1, 3)); CERASTES_CHECK(cerastes_forall(nonneg, &g[1], 3)); CERASTES_CHECK(first(g + 1, 3) == 2); CERASTES_CHECK(lastof(&g[1], 3) == 4); CERASTES_CHECK(first(g + 3, 1) == 4); CERASTES_CHECK(cerastes_forall(nonneg, h, 3)); CERASTES_CHECK(cerastes_forall(nonneg, h + 1, 2)); CERASTES_CHECK(cerastes_forall(le2, g, g + 1, 3)); CERASTES_CHECK(cerastes_forall(le2, s2 + 1, s2 + 2, 1));'),
 ('w', 'CERASTES_CHECK(cerastes_forall(nonneg, h + 1, 3)); /*W*/'),
 ('w', 'CERASTES_CHECK(cerastes_forall(nonneg, &h[3], 1)); /*W*/'),
 ('w', 'CERASTES_CHECK(first(h + 1, 3) == 1); /*W*/'),
 ('w', 'CERASTES_CHECK(lastof(&h[1], 3) == 3); /*W*/'),
 ('w', 'CERASTES_CHECK(lastof(h + 2, 3) == -4 || g[0] == -1); /*W*/'),
 ('w', 'CERASTES_CHECK(cerastes_forall(nonneg, g + 2, 3)); /*W*/'),
 ('w', 'CERASTES_CHECK(cerastes_forall(nonneg, g + 5, 0)); /*W*/'),
 ('w', 'CERASTES_CHECK(cerastes_forall(le2, s2 + 1, s2 + 2, 2)); /*W*/'),
 ('w', 'CERASTES_CHECK(cerastes_forall(le2, s2, s2 + 1, 1)); /*W*/'),
 ('ok', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, g + 1, 3) && first(g + 1, 3) == 2 && lastof(&g[1], 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }'),
 ('w', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, h + 1, 3)) /*W*/\n  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }'),
 ('w', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && first(h + 1, 3) == 1) /*W*/\n  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }'),
 ('w', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && first(g + 1, 3) == 2) /*W*/\n  CERASTES_DECREASES(3 - i) while (i < 3) { g[1] = 7; i++; }'),
 ('ok', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && first(g + 1, 3) == 2 && cerastes_forall(nonneg, g + 1, 3)) CERASTES_DECREASES(3 - i) while (i < 3) { g[0] = 7; i++; }'),
 ('w', 'int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, g + 1, 3)) /*W*/\n  CERASTES_DECREASES(3 - i) while (i < 3) { g[3] = -7; i++; }'),
 ('ok', 'static int sl[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, sl + 1, 3)); CERASTES_CHECK(first(sl + 1, 3) == 2); CERASTES_CHECK(lastof(&sl[2], 2) == 4);'),
 ('w', 'static int sl[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, sl, 3)); /*W*/'),
 ('w', 'static int sl[4] = {-1, 2, 3, 4}; CERASTES_CHECK(first(sl + 1, 4) == 2 || g[0] == -1); /*W*/'),
]
for k, (kind, body) in enumerate(checks):
    with open(os.path.join(D, f'c1_{k:02d}_{kind}.c'), 'w') as f:
        f.write(H + 'int main(void)\n{\n  ' + body + '\n  return g[0] + 1;\n}\n')
print(len(checks))

#!/usr/bin/env python3
# audit C-c B (W1): a range or element atom whose offset is a negative constant in many spellings; line 14 is the probe.
# The body holds `check(0 == 1)`: a function that verifies shows a vacuous `requires` (W-marked: it must not verify silently)
import os
D = os.path.dirname(os.path.abspath(__file__))
H = '''// audit C-c B (W1): a constant negative offset of an atom; line 14 is the probe (W: a function that verifies does so vacuously)
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
enum E { QM = -1, QP = 1 };
static const int cm = -1;
//
//
//
//
//
//
// probe:
'''
forms = [
 'p + (0 - 1)', '&p[0 - 1]', 'p + (1 ? -1 : 0)', 'p + (0 ? 1 : -1)', 'p + (1 == 1 ? -1 : 0)', 'p + (-1 >> 1)', 'p + (-1 << 0)', 'p + ~0', 'p + (3 / -1)',
 'p + (-5 % 3)', 'p + (!0 - 2)', 'p + (true - 2)', 'p + (0u - 1)', 'p + (int)(0u - 1)', 'p + (sizeof(int) - 8)', 'p + ((int)sizeof(int) - 8)',
 'p + (2147483647 + 1)', 'p + (QM + 0)', 'p + (int)QM', 'p + (0 - QP)', 'p + (__int128)-1', 'p + ((__int128)0 - 1)', 'p + (long)(0 - 1)',
 'p + (unsigned char)(0 - 1)', 'p + -(2 - 1)', 'p + (k - k - 1)', 'p + (0 * k - 1)', 'p + (-1 & -1)', 'p + (-2 | 1)', 'p + (0 ^ -1)', 'p + (INT_MIN)',
 'p + (cm + 0)', 'p + (-1LL)', 'p + (0LL - 1)', 'p + ((long long)0 - 1)', 'p + (-(1 << 3))', 'p + (0 - (1 << 3))', 'p + (1 - sizeof(int))', 'p + (short)-1', 'p + (0 - (short)1)',
 'p + (2 - 1)', 'p + (-1 + 2)', 'p + (QM + 1)',
]
n = 0
for i, f in enumerate(forms):
    body = ('int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(' + f + ', n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(' + f + ', n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; } /*W*/\n')
    open(os.path.join(D, f'e_r{i:02d}.c'), 'w').write(H + body); n += 1
for i, f in enumerate(['p[0 - 1]', 'p[-1 >> 1]', 'p[1 ? -1 : 0]', '*(p + (0 - 1))', 'p[~0]', 'p[QM + 0]', 'p[(int)QM]', 'p[!0 - 2]', 'p[0u - 1]', 'p[2 - 1]']):
    body = ('int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns(' + f + ') && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns(' + f + ')) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; } /*W*/\n')
    open(os.path.join(D, f'e_e{i:02d}.c'), 'w').write(H + body); n += 1
print(n)

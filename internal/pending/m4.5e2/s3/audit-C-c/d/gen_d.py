#!/usr/bin/env python3
# audit C-c A.5: one refused (or open) form per file: d_<group><nn>.c; the probed line is line 14 in every file
import os
D = os.path.dirname(os.path.abspath(__file__))
H = '''// audit C-c A.5: a form that must be refused at its C line (R-marked), or whose verdict is recorded (?-marked); line 14 is the probe
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { QM = -1, QP = 1 };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool ge_star(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= *a; }
CERASTES_PURE bool nn_val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE bool xnonneg(int i, const struct P *a, int n) { return !(0 <= i && i < n) || a[i].x >= 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
// probe:
'''
def contract(x, mark):
    return ('void f(const int *p, int n, int k) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && 0 <= k && k <= 1 && ' + x + ') /*' + mark + '*/\n'
            '    CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; (void)k; }\n')
def check(x, mark, pre=''):
    return ('int c(void) { int a[4] = {1, 2, 3, 4}; int *q = a; int k = 1; int x = 5; ' + pre + 'CERASTES_CHECK(' + x + '); /*' + mark + '*/\n'
            '  return a[0] + x + k + (q == a); }\n')
def inv(x, mark):
    return ('int c(void) { int a[4] = {1, 2, 3, 4}; int *q = a; int k = 1; int x = 5; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && ' + x + ') /*' + mark + '*/\n'
            '  CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + x + k + (q == a); }\n')
P = []
for i, (x, m) in enumerate([
    ('cerastes_forall(nonneg, p - 1, n)', 'R'), ('cerastes_forall(nonneg, p + k, n - 1)', 'R'), ('cerastes_forall(nonneg, &p[k], n - 1)', 'R'),
    ('cerastes_forall(nonneg, p + -1, n)', 'R'), ('cerastes_forall(nonneg, &p[-1], n)', 'R'), ('cerastes_forall(nonneg, p + (0 - 1), n)', 'R'),
    ('cerastes_forall(nonneg, p + (2 - 1), n - 1)', 'R'), ('cerastes_forall(nonneg, p + QM, n)', 'R'), ('cerastes_forall(nonneg, &*(p + 1), n - 1)', '?'),
    ('cerastes_forall(nonneg, (k ? p + 1 : p), n - 1)', 'R'), ('cerastes_forall(ge_first, p + 1, n - 1)', 'R'), ('cerastes_forall(ge_star, p + 1, n - 1)', 'R'),
    ('cerastes_forall(nn_val, p + 1, p + 1, n - 1)', 'R'), ('cerastes_forall(nonneg, (p + 1) + 1, n - 2)', '?'), ('cerastes_forall(nonneg, &(p + 1)[1], n - 2)', '?'),
    ('cerastes_forall(nonneg, p + 10000000000000000, 0)', 'R'), ('cerastes_forall(nonneg, p + true, n - 1)', '?'), ('cerastes_forall(nonneg, p + 1u, n - 1)', '?'),
    ('cerastes_forall(nonneg, p + 1L, n - 1)', '?'), ("cerastes_forall(nonneg, p + 'a', 0)", '?'), ('cerastes_forall(nonneg, p + sizeof(int), 0)', '?'),
    ('cerastes_forall(nonneg, p + QP, n - 1)', '?'), ('cerastes_forall(nonneg, (const int *)(p + 1), n - 1)', '?'), ('cerastes_forall(nonneg, p + (int)1, n - 1)', '?'),
    ('cerastes_forall(nonneg, &p[0], n)', '?'), ('cerastes_forall(nonneg, p + 0, n)', '?'), ('cerastes_forall(nonneg, 1 + p, n - 1)', '?'),
    ('cerastes_forall(nonneg, p + 9999999999999999, 0)', '?'), ('cerastes_forall(nonneg, p + +1, n - 1)', '?'), ('cerastes_forall(nonneg, p + -(-1), n - 1)', '?'),
    ]):
    P.append((f'q{i:02d}', contract(x, m)))
for i, (x, m) in enumerate([
    ('first(p - 1, n) == 0', 'R'), ('first(p + k, n - 1) == 0', 'R'), ('first(&p[k], n - 1) == 0', 'R'), ('first(p + -1, n) == 0', 'R'), ('first(&p[-1], n) == 0', 'R'),
    ('first(p + (0 - 1), n) == 0', 'R'), ('first(p + (2 - 1), n - 1) == 0', 'R'), ('first(&*(p + 1), n - 1) == 0', '?'), ('first((k ? p + 1 : p), n - 1) == 0', 'R'),
    ('first((p + 1) + 1, n - 2) == 0', '?'), ('first(p + QM, n) == 0', 'R'), ('pick(p - 1, 0) == 0', '?'), ('pick(p + k, 0) == 0', '?'), ('pick(p + -1, 0) == 0', '?'),
    ('first(1 + p, n - 1) == 0', '?'), ('first(p + true, n - 1) == 0', '?'), ('first(p + 1u, n - 1) == 0', '?'), ('first(p + 10000000000000000, 1) == 0', 'R'),
    ('pick((k ? p + 1 : p), 0) == 0', '?'), ('first(&p[0], n) == 0', '?'),
    ]):
    P.append((f'a{i:02d}', contract(x, m)))
for i, (x, m, pre) in enumerate([
    ('cerastes_forall(nonneg, q - 1, 1)', 'R', ''), ('cerastes_forall(nonneg, q + k, 1)', 'R', ''), ('cerastes_forall(nonneg, a + k, 1)', 'R', ''),
    ('cerastes_forall(nonneg, &a[k], 1)', 'R', ''), ('cerastes_forall(nonneg, &x, 1)', 'R', ''), ('cerastes_forall(nonneg, &a[-1], 1)', 'R', ''),
    ('cerastes_forall(ge_first, a + 1, 2)', 'R', ''), ('first(q - 1, 1) == 0', 'R', ''), ('first(q + k, 1) == 2', 'R', ''), ('first(&x, 1) == 5', '?', ''),
    ('first(k ? a + 1 : a, 1) == 2', 'R', ''), ('cerastes_forall(nonneg, q2 + 1, 2)', 'R', 'int *q2 = a; int **qq = &q2; (void)qq; '),
    ('first(q2 + 1, 2) == 2', 'R', 'int *q2 = a; int **qq = &q2; (void)qq; '), ('cerastes_forall(nonneg, (a + 1) + 1, 1)', '?', ''), ('first((q + 1) + 1, 1) == 3', '?', ''),
    ('cerastes_forall(nonneg, 1 + a, 2)', '?', ''), ('first(1 + q, 1) == 2', '?', ''), ('cerastes_forall(nonneg, a + -1, 1)', 'R', ''), ('first(a - 1, 1) == 0', 'R', ''),
    ('cerastes_forall(nonneg, &*(q + 1), 2)', '?', ''), ('first(&*(a + 1), 2) == 2', '?', ''), ('cerastes_forall(nn_val, a + 1, a + 1, 2)', 'R', ''),
    ('cerastes_forall(nonneg, a + true, 2)', '?', ''), ('first(a + (2 - 1), 1) == 2', 'R', ''),
    ]):
    P.append((f'k{i:02d}', check(x, m, pre)))
for i, (x, m) in enumerate([
    ('cerastes_forall(nonneg, q + k, 1)', 'R'), ('first(q + k, 1) == 2', 'R'), ('cerastes_forall(nonneg, q - 1, 1)', 'R'), ('first(a - 1, 1) == 2', 'R'),
    ('cerastes_forall(ge_first, a + 1, 2)', 'R'), ('cerastes_forall(nonneg, &x, 1)', 'R'), ('first(1 + a, 1) == 2', '?'), ('cerastes_forall(nonneg, 1 + q, 2)', '?'),
    ]):
    P.append((f'i{i:02d}', inv(x, m)))
P.append(('p00', 'CERASTES_PURE int g2(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && cerastes_forall(nonneg, a + 1, n - 1)) /*R*/\n{ return a[0]; }\n'))
P.append(('p01', 'CERASTES_PURE int g3(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n) { return first(a + 1, n - 1); } /*R*/\n'))
P.append(('p02', 'CERASTES_PURE int g4(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n) CERASTES_ENSURES(r, r == first(a + 1, n - 1)) /*R*/\n{ return a[1]; }\n'))
P.append(('p03', 'CERASTES_PURE int g5(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && first(a + 1, n - 1) == 0) /*R*/\n{ return a[0]; }\n'))
P.append(('p04', 'CERASTES_PURE int g6(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && pick(a + 1, 0) == 0) /*R*/\n{ return a[0]; }\n'))
P.append(('s00', 'void g(const struct P *s, int n) CERASTES_REQUIRES(cerastes_reads_range(s, n) && 2 <= n && cerastes_forall(xnonneg, s + 1, n - 1)) /*R*/\n    CERASTES_ENSURES(cerastes_reads_range(s, n)) { (void)s; (void)n; }\n'))
P.append(('s01', 'void g(int **pp, int n) CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns_range(*pp, n) && 2 <= n && cerastes_forall(nonneg, *pp + 1, n - 1)) /*R*/\n    { (void)pp; (void)n; }\n'))
P.append(('s02', 'void g(int **pp, int n) CERASTES_REQUIRES(cerastes_owns_range(pp, 2) && cerastes_forall(nonneg, *(pp + 1), n)) /*R*/\n    { (void)pp; (void)n; }\n'))
P.append(('s03', 'void g(int **pp, int n) CERASTES_REQUIRES(cerastes_owns_range(pp, 2) && first(*(pp + 1), n) == 0) /*R*/\n    { (void)pp; (void)n; }\n'))
P.append(('s04', 'int g(void) { struct P v[3] = {{1, 2}, {3, 4}, {5, 6}}; CERASTES_CHECK(cerastes_forall(xnonneg, v + 1, 2)); /*R*/\n  return v[0].x; }\n'))
for name, body in P:
    with open(os.path.join(D, f'd_{name}.c'), 'w') as f:
        f.write(H + body)
print(len(P))

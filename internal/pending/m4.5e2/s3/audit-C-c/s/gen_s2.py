#!/usr/bin/env python3
# audit C-c C: C++ spellings that must be refused, one per file (s2_<nn>.cpp), probe at line 6
import os
D = os.path.dirname(os.path.abspath(__file__))
H = '''// audit C-c C: a C++ spelling that must be refused (R-marked) or whose verdict is recorded (?); line 6 is the probe
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int* a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n)]] { return a[0]; }
int g[4];
'''
F = [
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(p, n) && 1 <= n)]] [[cerastes::ensures(cerastes::owns_range(p + 1, n))]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(p + 1, n) && 1 <= n)]] [[cerastes::ensures(cerastes::owns_range(&p[2], n))]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(p - 1, n) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(1 + p, n) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns(p[-1]) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(p + (0 - 1), n) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int n) [[cerastes::requires(cerastes::owns_range(g + 1, 2) && 1 <= n)]] { (void)n; }', 'R'),
 ('void f(int* p) [[cerastes::requires(cerastes::owns(p[0]))]] [[cerastes::ensures(cerastes::owns_range(p, 1L))]] { (void)p; }', 'R'),
 ('void f(int* p) [[cerastes::requires(cerastes::owns_range(p, 1L))]] [[cerastes::ensures(cerastes::owns(p[0]))]] { (void)p; }', 'R'),
 ('void f(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && cerastes::forall([](int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, p + 1, n - 1))]] { (void)p; (void)n; }', '?'),
 ('void f(const int* p, int n, int k) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && 0 <= k && k <= 1 && cerastes_forall(nonneg, p + k, n - 1))]] { (void)p; (void)n; (void)k; }', 'R'),
 ('void f(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && first(p - 1, n) == 0)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::live(p + 1) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns_range(p + 1, n) && cerastes::owns(*p) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, int n) [[cerastes::requires(cerastes::owns(p[1]) && cerastes::owns(p[2]) && 1 <= n)]] { (void)p; (void)n; }', 'R'),
 ('void f(int* p, bool b, int n) [[cerastes::requires(cerastes::owns_range(p + b, n) && 1 <= n)]] [[cerastes::ensures(cerastes::owns_range(p + b, n))]] { (void)p; (void)n; (void)b; }', '?'),
]
for i, (f, m) in enumerate(F):
    open(os.path.join(D, f's2_{i:02d}.cpp'), 'w').write(H + f + ' /*' + m + '*/\n')
print(len(F))

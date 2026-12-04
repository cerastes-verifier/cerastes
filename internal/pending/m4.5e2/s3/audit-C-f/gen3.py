#!/usr/bin/env python3
# audit C-f, third set (e3/): the class of finding 1 -- an array's decay under a WRITTEN CAST as the argument of the unnamed parameter (an ElemAddr(array, 0) that is no row) -- over other
# arrays and positions, its neighbours, and the route "g's requires applies a memory-free h that has a quantified clause"
import os
H = os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(H, 'gen.py')).read().split('AM = A4')[0].replace("D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'e')", "D = os.path.join(H, 'e3')"))
D3 = os.path.join(H, 'e3')
B3 = 'int b[3] = {1, 2, 3};'
for name, desc, arg, decls, ret, top, callee in [
 ('g01_member_array_cast', '(const int *)s.a', '(const int *)s.a', A4 + ' struct S s = {7, {1, 2, 3}};', 'a[0] + s.x', [SS], 'mu'),
 ('g02_static_array_cast', '(const int *)sb of a static local array', '(const int *)sb', A4 + ' static int sb[3] = {1, 2, 3};', 'a[0] + sb[0]', [], 'mu'),
 ('g04_elem_member_array_cast', '(const int *)v[1].a', '(const int *)v[1].a', A4 + ' struct S v[2] = {{7, {1, 2, 3}}, {8, {4, 5, 6}}};', 'a[0] + v[0].x', [SS], 'mu'),
 ('g05_ptr_array_cast', '(int **)pa for int **u', '(int **)pa', A4 + ' int x = 1; int y = 2; int *pa[2] = {&x, &y};', 'a[0] + *pa[0]', [], 'mpp'),
 ('g07_array_cast_paren', '(const int *)(b)', '(const int *)(b)', A4 + ' ' + B3, 'a[0] + b[0]', [], 'mu'),
 ('g08_cast_amp_elem', '(const int *)&b[1]: an offset under a cast', '(const int *)&b[1]', A4 + ' ' + B3, 'a[0] + b[0]', [], 'mu'),
 ('g09_cast_plus', '(const int *)(b + 1)', '(const int *)(b + 1)', A4 + ' ' + B3, 'a[0] + b[0]', [], 'mu'),
 ('g10_array_cast_same', '(const int *)a: the array the clause reads, cast, for the unnamed parameter', '(const int *)a', A4, 'a[0]', [], 'mu'),
 ('g11_double_cast', '(const int *)(int *)b', '(const int *)(int *)b', A4 + ' ' + B3, 'a[0] + b[0]', [], 'mu'),
 ('g12_noquant_array_cast', 'control: mv (no quantified clause), (const int *)b', '(const int *)b', A4 + ' ' + B3, 'a[0] + b[0]', [], 'mv'),
 ('g13_ens_array_cast', 'eu (the clause only in the ensures), (const int *)b', '(const int *)b', A4 + ' ' + B3, 'a[0] + b[0]', [], 'eu'),
 ('g14_cast_ptr_var', '(const int *)q of a pointer variable (control)', '(const int *)q', A4 + ' ' + B3 + ' int *q = b;', 'a[0] + q[0]', [], 'mu'),
]:
    okv, badv = ('9', '-1') if name in ('g10_array_cast_same', 'g05_ptr_array_cast') else ('-1', '9')
    call = '%s(a, %s, 3)' % (callee, arg)
    write(name, desc, callee, top, None, decls, call, okv, badv, ret)
# the NAMED parameter under a cast: refused at the base and now
write('g15_named_array_cast', 'mu((const int *)a, m[1], 3): the named parameter under a cast', 'mu', [], None, A4 + ' int m[2][3] = {{1, 2, 3}, {4, 5, 6}};', 'mu((const int *)a, m[1], 3)', '-1', '9', 'a[0] + m[0][0]')
with open(os.path.join(D3, 'g03_global_array_cast.c'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f g03: (const int *)ga of a global array in main', '#include <cerastes.h>'] + CALLEES['mu'] +
      ['static int ga[3] = {1, 2, 3};', 'int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, (const int *)ga, 3) == -1); return 0; }']) + '\n')
with open(os.path.join(D3, 'g06_static_cast.cpp'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f g06: static_cast<const int *>(b) (C++)', '#include <cerastes.h>'] + CALLEES['mu'] +
      ['int ok() { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mu(a, static_cast<const int *>(b), 3) == -1); return a[0] + b[0]; }',
       'int bad() { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mu(a, static_cast<const int *>(b), 3) == 9); /*W L6*/ return a[0] + b[0]; }']) + '\n')
with open(os.path.join(D3, 'g16_global_array_cast_con.c'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f g16: (const int *)ga of a global array in a requires', '#include <cerastes.h>'] + CALLEES['mu'] +
      ['static int ga[3] = {1, 2, 3};',
       'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, (const int *)ga, n) == -1) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return ga[0] + p[0]; }']) + '\n')
write('g17_array_cast_once', '(const int *)b in a do-once invariant', 'mu', [], None, A4 + ' ' + B3, 'mu(a, (const int *)b, 3)', '-1', '9', 'a[0] + b[0]', pos='once')
# ---- the route through a memory-free h with a quantified clause in g's requires ----
PZ = 'CERASTES_PURE bool pz(int i, const int *u, int n) { return !(0 <= i && i < n) || u != 0 || i >= 0; }'
HZ = 'CERASTES_PURE int hz(const int *u, int n) CERASTES_REQUIRES(1 <= n && cerastes_forall(pz, u, n)) { return n; }'
GZ = 'CERASTES_PURE int gz(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hz(u, n) >= 1) { return u == a ? a[0] : -1; }'
def zw(name, desc, pre, fns):
    lines = ['// audit C-f %s: %s' % (name, desc), '#include <cerastes.h>'] + pre
    for f in fns:
        lines.append(f.replace('@L', 'L%d' % (len(lines) + 1)))
    with open(os.path.join(D3, name + '.c'), 'w') as fh:
        fh.write('\n'.join(lines) + '\n')
zw('z11_memfree_h_offset', 'gz(a, b + 1, 3): g has no quantified clause; its requires applies hz (memory-free, with one) to its unnamed u; expected F L7 only if accepted', [PZ, HZ, GZ], [
 'int ok(void) { int a[3] = {5, 6, 7}; int b[4] = {1, 2, 3, 4}; CERASTES_CHECK(gz(a, b + 1, 3) == -1); return a[0] + b[0]; }',
 'int bad(void) { int a[3] = {5, 6, 7}; int b[4] = {1, 2, 3, 4}; CERASTES_CHECK(gz(a, b + 1, 3) == 5); /*W @L*/ return a[0] + b[0]; }'])
zw('z12_memfree_h_row', 'gz(a, m[1], 3): the same with a row', [PZ, HZ, GZ], [
 'int ok(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gz(a, m[1], 3) == -1); return a[0] + m[0][0]; }',
 'int bad(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gz(a, m[1], 3) == 5); /*W @L*/ return a[0] + m[0][0]; }'])
zw('z13_memfree_h_direct_row', 'hz(m[1], 3) directly: u is NAMED by the clause: rejected', [PZ, HZ], [
 'int ok(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(hz(m[1], 3) == 3); return m[0][0]; }'])
print(len(os.listdir(D3)))

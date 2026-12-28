#include <cerastes.h>
#include <stddef.h>

namespace n1 { struct P { int x; int y; }; template <class T> struct B { T v; int w; }; }
[[cerastes::pure]] bool fr(int i, const n1::P* p, int n) { return !(0 <= i && i < n) || p[i].x > p[i].y; }
[[cerastes::pure]] bool ft(int i, const n1::B<long>* p, int n) { return !(0 <= i && i < n) || p[i].v > 0; }
[[cerastes::pure]] bool rr(int i, const n1::P* p, int n, int m) { return !(0 <= i && i < n) || p[i].x > m; }
int u1(const n1::P* p, int n, const n1::P& q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(q) && cerastes_forall(fr, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads(q) && r == 1) { return 1; }
int u2(const n1::B<long>* p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(ft, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(ft, p, n)) { return 1; }
int u3() CERASTES_ENSURES(r, r == 1) { n1::P v[2] = {{2, 1}, {3, 1}}; return u1(v, 2, v[1]); }

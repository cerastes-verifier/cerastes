#include <cerastes.h>
#include <stddef.h>

struct Q { int a[3]; int c; };
struct In { int a; unsigned char b; };
enum Col { RED, BLUE };
struct P { struct Q *q; int v; struct In in; enum Col e; bool u; long long w; const char *s; int arr[4]; struct In *ip; };
CERASTES_PURE bool f_q(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].q != 0; }
CERASTES_PURE bool f_ip(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].ip != 0; }
CERASTES_PURE bool f_s(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].s != 0; }
CERASTES_PURE bool f_in(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].in.a > p[i].in.b; }
CERASTES_PURE bool f_e(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].e == RED; }
CERASTES_PURE bool f_u(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].u; }
CERASTES_PURE bool f_w(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].w > 5; }
int gq(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_q, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(f_q, p, n)) { (void)p; (void)n; return 1; }
int gip(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_ip, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(f_ip, p, n)) { (void)p; (void)n; return 1; }
int gin(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_in, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(f_in, p, n)) { (void)p; (void)n; return 1; }
int ge(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_e, p, n) && cerastes_forall(f_u, p, n) && cerastes_forall(f_w, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(f_e, p, n) && cerastes_forall(f_u, p, n) && cerastes_forall(f_w, p, n)) { (void)p; (void)n; return 1; }

#include <cerastes.h>
#include <stddef.h>
enum E { E0, E1, E2 };
struct In { int a; int b; };
struct R { int a; struct In in; bool on; enum E e; const int *q; int z[2]; };
static int G1 = 4;
CERASTES_PURE bool nest_at(int i, const struct R *p, int n) { return !(0 <= i && i < n) || (p[i].in.b == 7 && p[i].in.a == 1); }
CERASTES_PURE bool on_at(int i, const struct R *p, int n) { return !(0 <= i && i < n) || (p[i].on && p[i].e == E1); }
CERASTES_PURE bool nn_at(int i, const struct R *p, int n) { return !(0 <= i && i < n) || p[i].q != 0; }
void nest(const struct R *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(nest_at, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void on(const struct R *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(on_at, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void nn(const struct R *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(nn_at, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
static const struct R A[2] = {{7, {1, 7}, true, E1, &G1, {1, 2}}, {1, {1, 7}, true, E1, &G1, {0, 0}}};
static const struct R B[2] = {{7, {1, 7}, true, E1, &G1, {1, 2}}, {1, {7, 1}, true, E2, 0, {0, 0}}};
static const struct R C[2] = {{7, {1, 7}, true, E1, &G1, {1, 2}}};
void a1(void) { nest(A, 2); }
void a2(void) { on(A, 2); }
void a3(void) { nn(A, 2); }
void b1(void) { nest(B, 2); } // F
void b2(void) { on(B, 2); } // F
void b3(void) { nn(B, 2); } // F
void b4(void) { nest(B, 1); on(B, 1); nn(B, 1); }
void c1(void) { nest(C, 2); } // F
void c2(void) { on(C, 2); } // F
void c3(void) { nn(C, 2); } // F
void v(void) { nest(A, 2); CERASTES_CHECK(false); } // F

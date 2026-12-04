// audit C-a item 6: the value form in a CONTRACT over a base that is not a pointer parameter: every marked function must be rejected at its line
#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; int *q; };
struct V { int *p; int n; };
int g[8];
static int sg[8];

int b01(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && g + 1 != p) { (void)p; return n; }            // L9
int b02(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && &g[1] != p) { (void)p; return n; }           // L10
int b03(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && sg + 1 != p) { (void)p; return n; }          // L11
int b04(struct S *s, int *p) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_live(p) && &s->a[1] != p) { (void)s; (void)p; return 0; }   // L12
int b05(struct S *s, int *p) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_live(p) && s->a + 1 != p) { (void)s; (void)p; return 0; }   // L13
int *b06(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r + 1 != p) { (void)n; return p; }  // L14
int *b07(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && &r[1] != p) { (void)n; return p; } // L15
int *b08(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r - 1 != p) { (void)n; return p; }  // L16
int b09(int (*m)[3], int n) CERASTES_REQUIRES(cerastes_owns_range(m, n) && n > 1 && m + 1 != m) { (void)n; return n; }       // L17
int b10(int (*m)[3], int n) CERASTES_REQUIRES(cerastes_owns_range(m, n) && n > 1 && &m[1] != m) { (void)n; return n; }       // L18
int b11(int **pp, int *p) CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_live(p) && *pp + 1 != p) { (void)pp; (void)p; return 0; }  // L19 loaded base
int b12(struct S *s, int *p) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_live(p) && s->q + 1 != p) { (void)s; (void)p; return 0; }  // L20 loaded member
int b13(struct V v, int *p) CERASTES_REQUIRES(cerastes_live(p) && v.p + 1 != p) { (void)v; (void)p; return 0; }               // L21 a by-value structure's member
int b14(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && (p + 1) + 1 != q) { (void)p; (void)q; return n; }  // L22 nested: base is no parameter
int b15(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && &p[1] + 1 != q) { (void)p; (void)q; return n; }    // L23
int b16(int *p, int n, int *q, int c) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && (c ? p : q) + 1 != q) { (void)p; (void)q; return n; }  // L24
int b17(int n) CERASTES_REQUIRES(cerastes_reads(g) && n > 1 && *(g + 1) == 0) { return n; }                              // L25 read at an offset over a global
int b18(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && &*p + 1 != q) { (void)p; (void)q; return n; }      // L26 (C23 folds &*p to p: may be accepted there)
int b19(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && (int *)p + 1 != q) { (void)p; (void)q; return n; } // L27 a cast base
int b20(const int *p, int n, int *q) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && p + 1 != q) { (void)p; (void)q; return n; } // L28 const pointee vs int*: comparison of different types?

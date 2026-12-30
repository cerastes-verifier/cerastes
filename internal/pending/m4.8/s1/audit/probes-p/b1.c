#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; int z; };
int g1; int g2; struct S gs1; struct S gs2; int ga[4]; int gb[4];
void c0(void) { int a = 0; int b = 0; int *p = &a; int *q = &b; int r = p < q; }
void c1(void) { struct S s; struct S t; int *p = &s.x; int *q = &t.y; int r = p < q; }
void c2(void) { int *p = &g1; int *q = &g2; int r = p < q; }
void c3(void) { int *p = &gs1.x; int *q = &gs2.y; int r = p < q; }
void c4(void) { static int k1; static int k2; int *p = &k1; int *q = &k2; int r = p < q; }
void c5(void) { const char *p = "ab"; const char *q = "cd"; int r = p < q; }
void c6(void) { int *p = (int *)malloc(sizeof(int)); int *q = (int *)malloc(sizeof(int)); if (p != NULL && q != NULL) { int r = p < q; } free(p); free(q); }
void c7(struct S a, struct S b) { int *p = &a.x; int *q = &b.x; int r = p < q; }
void c8(struct S *a, struct S *b) CERASTES_REQUIRES(a != NULL && b != NULL && cerastes_owns_block(a) && cerastes_owns_block(b)) CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) { int *p = &a->x; int *q = &b->y; int r = p < q; }
void c9(void) { struct S s; s.x = 0; s.y = 0; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 0; struct S t = s; int *p = &s.x; int *q = &t.x; int r = p < q; }
void c10(void) { int *p = ga; int *q = gb; int r = p < q; }
void c11(void) { int a = 0; int *p = &a; int *q = &g1; int r = p < q; }
void c12(void) { int *p = &gs1.x; int *q = &g1; int r = p <= q; }
void c13(void) { struct S s; int *p = &s.x; int *q = &gs1.y; int r = p >= q; }
void c14(void) { struct S s; int *p = &s.x; int *q = (int *)malloc(sizeof(int)); if (q != NULL) { int r = p > q; } free(q); }
void c15(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); struct S *k = (struct S *)malloc(sizeof(struct S)); if (h != NULL && k != NULL) { int *p = &h->x; int *q = &k->y; int r = p < q; } free(h); free(k); }
void c16(int *p, int *q) CERASTES_REQUIRES(p != NULL && q != NULL) { int r = p < q; }
void c17(void) { struct S s; struct S *ps = &s; int *q = &s.x; CERASTES_CHECK(!(ps == NULL)); int a = 0; int *pa = &a; int r = q < pa; }
void c18(void) { int a[2]; int b[2]; int *p = a + 2; int *q = b; int r = p <= q; }
void c19(void) { struct S s; struct S t; int *p = &s.z + 1; int *q = &t.x; int r = p <= q; }
int main(void) { return 0; }

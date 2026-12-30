#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; int z; };
struct In { int x; int y; };
static struct S gs;
static struct In gv[2];

/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
/* refused: a counted allocation of structures (M8) */
void f7_1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = x0 < z0; CERASTES_CHECK(r == 1); free(h); }
void f7_0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = x0 < z0; CERASTES_CHECK(r == 0); free(h); }
void f8_1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 3 <= z0; CERASTES_CHECK(r == 1); free(h); }
void f8_0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 3 <= z0; CERASTES_CHECK(r == 0); free(h); }
void f9_1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 2 < z0; CERASTES_CHECK(r == 1); free(h); }
void f9_0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 2 < z0; CERASTES_CHECK(r == 0); free(h); }
void f10_1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = z0 + 1 > a0 + 3; CERASTES_CHECK(r == 1); free(h); }
void f10_0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = z0 + 1 > a0 + 3; CERASTES_CHECK(r == 0); free(h); }
void f11_1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 > x0; CERASTES_CHECK(r == 1); free(h); }
void f11_0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 > x0; CERASTES_CHECK(r == 0); free(h); }
void f12_1(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tx < tz; CERASTES_CHECK(r == 1);  }
void f12_0(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tx < tz; CERASTES_CHECK(r == 0);  }
void f13_1(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 3 <= tz; CERASTES_CHECK(r == 1);  }
void f13_0(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 3 <= tz; CERASTES_CHECK(r == 0);  }
void f14_1(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 1 < tz; CERASTES_CHECK(r == 1);  }
void f14_0(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 1 < tz; CERASTES_CHECK(r == 0);  }
void f15_1(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tz > tx; CERASTES_CHECK(r == 1);  }
void f15_0(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tz > tx; CERASTES_CHECK(r == 0);  }
void f16_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gx < gy; CERASTES_CHECK(r == 1);  }
void f16_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gx < gy; CERASTES_CHECK(r == 0);  }
void f17_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = ga + 3 <= gz; CERASTES_CHECK(r == 1);  }
void f17_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = ga + 3 <= gz; CERASTES_CHECK(r == 0);  }
void f18_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gz > ga + 1; CERASTES_CHECK(r == 1);  }
void f18_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gz > ga + 1; CERASTES_CHECK(r == 0);  }
void f19_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0y < v1x; CERASTES_CHECK(r == 1);  }
void f19_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0y < v1x; CERASTES_CHECK(r == 0);  }
void f20_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0x < v0y; CERASTES_CHECK(r == 1);  }
void f20_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0x < v0y; CERASTES_CHECK(r == 0);  }
void f21_1(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gy + 1 <= ga; CERASTES_CHECK(r == 1);  }
void f21_0(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gy + 1 <= ga; CERASTES_CHECK(r == 0);  }
void f22_1(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kx < kz; CERASTES_CHECK(r == 1);  }
void f22_0(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kx < kz; CERASTES_CHECK(r == 0);  }
void f23_1(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = ka + 3 >= kz; CERASTES_CHECK(r == 1);  }
void f23_0(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = ka + 3 >= kz; CERASTES_CHECK(r == 0);  }
void f24_1(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kz >= ka + 2; CERASTES_CHECK(r == 1);  }
void f24_0(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kz >= ka + 2; CERASTES_CHECK(r == 0);  }
void r0(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { int *x0 = &p[0].x; int *y0 = &p[0].y; int r = x0 < y0; CERASTES_CHECK(r == 1); }
void r1(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { int *y0 = &p[0].y; int *x1 = &p[1].x; int r = y0 < x1; CERASTES_CHECK(r == 1); }
void r2(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { int *y0 = &p[0].y; int *x1 = &p[1].x; int r = y0 < x1; CERASTES_CHECK(r == 0); }
void r3(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { int *x0 = &p[0].x; int *x1 = &p[1].x; CERASTES_CHECK(!(x1 < x0)); }
void r4(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { int *x0 = &p[0].x; int *x1 = &p[1].x; CERASTES_CHECK(x0 < x1); }
void r5(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { struct In *e0 = &p[0]; struct In *e1 = &p[1]; int r = e0 < e1; CERASTES_CHECK(r == 1); }
void r6(struct In *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { struct In *e0 = &p[0]; struct In *e1 = &p[1]; int r = e0 < e1; CERASTES_CHECK(r == 0); }
int main(void) { return 0; }

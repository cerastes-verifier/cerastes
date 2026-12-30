#include <stdio.h>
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
__attribute__((noinline)) int g7(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return -1; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = x0 < z0; free(h); return r; }
__attribute__((noinline)) int g8(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return -1; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 3 <= z0; free(h); return r; }
__attribute__((noinline)) int g9(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return -1; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 + 2 < z0; free(h); return r; }
__attribute__((noinline)) int g10(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return -1; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = z0 + 1 > a0 + 3; free(h); return r; }
__attribute__((noinline)) int g11(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return -1; } int *x0 = &h->x; int *z0 = &h->z; int *a0 = h->a; int r = a0 > x0; free(h); return r; }
__attribute__((noinline)) int g12(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tx < tz;  return r; }
__attribute__((noinline)) int g13(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 3 <= tz;  return r; }
__attribute__((noinline)) int g14(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = ta + 1 < tz;  return r; }
__attribute__((noinline)) int g15(void) { struct S s; s.x = 1; s.y = 2; s.a[0] = 0; s.a[1] = 0; s.a[2] = 0; s.z = 3; struct S t = s; int *tx = &t.x; int *tz = &t.z; int *ta = t.a; int *sx = &s.x; int r = tz > tx;  return r; }
__attribute__((noinline)) int g16(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gx < gy;  return r; }
__attribute__((noinline)) int g17(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = ga + 3 <= gz;  return r; }
__attribute__((noinline)) int g18(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gz > ga + 1;  return r; }
__attribute__((noinline)) int g19(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0y < v1x;  return r; }
__attribute__((noinline)) int g20(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = v0x < v0y;  return r; }
__attribute__((noinline)) int g21(void) { int *gx = &gs.x; int *gy = &gs.y; int *ga = gs.a; int *gz = &gs.z; int *v0y = &gv[0].y; int *v1x = &gv[1].x; int *v0x = &gv[0].x; int r = gy + 1 <= ga;  return r; }
__attribute__((noinline)) int g22(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kx < kz;  return r; }
__attribute__((noinline)) int g23(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = ka + 3 >= kz;  return r; }
__attribute__((noinline)) int g24(void) { static struct S ks; int *kx = &ks.x; int *kz = &ks.z; int *ka = ks.a; int r = kz >= ka + 2;  return r; }
int main(void) {
  printf("7 %d\n", g7());
  printf("8 %d\n", g8());
  printf("9 %d\n", g9());
  printf("10 %d\n", g10());
  printf("11 %d\n", g11());
  printf("12 %d\n", g12());
  printf("13 %d\n", g13());
  printf("14 %d\n", g14());
  printf("15 %d\n", g15());
  printf("16 %d\n", g16());
  printf("17 %d\n", g17());
  printf("18 %d\n", g18());
  printf("19 %d\n", g19());
  printf("20 %d\n", g20());
  printf("21 %d\n", g21());
  printf("22 %d\n", g22());
  printf("23 %d\n", g23());
  printf("24 %d\n", g24());
  return 0; }

#include <stdio.h>
#include <stdlib.h>
#define CERASTES_INVARIANT(...)
#define CERASTES_DECREASES(...)
struct S { int x; int y; int a[3]; int z; };
struct In { int x; int y; };
struct Out { struct In i; int z; struct In j; int b[2]; };
struct W { char c; int a[2]; char d; long l; };
__attribute__((noinline)) int g0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px < py; return r; }
__attribute__((noinline)) int g1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py < px; return r; }
__attribute__((noinline)) int g2(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px <= py; return r; }
__attribute__((noinline)) int g3(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px >= py; return r; }
__attribute__((noinline)) int g4(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= py; return r; }
__attribute__((noinline)) int g5(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < py; return r; }
__attribute__((noinline)) int g6(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 > py; return r; }
__attribute__((noinline)) int g7(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 >= py; return r; }
__attribute__((noinline)) int g8(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 <= pz; return r; }
__attribute__((noinline)) int g9(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 < pz; return r; }
__attribute__((noinline)) int g10(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 >= pz; return r; }
__attribute__((noinline)) int g11(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 2 < pz; return r; }
__attribute__((noinline)) int g12(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > pa + 3; return r; }
__attribute__((noinline)) int g13(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > px; return r; }
__attribute__((noinline)) int g14(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 <= pa; return r; }
__attribute__((noinline)) int g15(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 < pa + 1; return r; }
__attribute__((noinline)) int g16(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 1 < pa + 2; return r; }
__attribute__((noinline)) int g17(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 >= pa + 3; return r; }
__attribute__((noinline)) int g18(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz >= pa + 3; return r; }
__attribute__((noinline)) int g19(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz > pa + 3; return r; }
__attribute__((noinline)) int g20(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= pz; return r; }
__attribute__((noinline)) int g21(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < pa + 1; return r; }
__attribute__((noinline)) int g22(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < iy; return r; }
__attribute__((noinline)) int g23(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy < oz; return r; }
__attribute__((noinline)) int g24(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < jx; return r; }
__attribute__((noinline)) int g25(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < jx; return r; }
__attribute__((noinline)) int g26(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy + 1 <= oz; return r; }
__attribute__((noinline)) int g27(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = jy + 1 <= ob; return r; }
__attribute__((noinline)) int g28(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < ob; return r; }
__attribute__((noinline)) int g29(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz + 1 <= ob; return r; }
__attribute__((noinline)) int g30(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ob + 2 > oz; return r; }
__attribute__((noinline)) int g31(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x0 < y0; return r; }
__attribute__((noinline)) int g32(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 < x1; return r; }
__attribute__((noinline)) int g33(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 > x0; return r; }
__attribute__((noinline)) int g34(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 + 1 <= x1; return r; }
__attribute__((noinline)) int g35(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 < y1; return r; }
__attribute__((noinline)) int g36(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 < r1; return r; }
__attribute__((noinline)) int g37(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 3 <= r1; return r; }
__attribute__((noinline)) int g38(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 1 < r0 + 2; return r; }
__attribute__((noinline)) int g39(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc < wd; return r; }
__attribute__((noinline)) int g40(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 <= wd; return r; }
__attribute__((noinline)) int g41(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 < wd; return r; }
__attribute__((noinline)) int g42(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q <= pz; return r; }
__attribute__((noinline)) int g43(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > pa; return r; }
__attribute__((noinline)) int g44(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q >= pz; return r; }
__attribute__((noinline)) int g45(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > px; return r; }
__attribute__((noinline)) int g46(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q < pz; return r; }
__attribute__((noinline)) int g47(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q > py; return r; }
__attribute__((noinline)) int g48(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q >= py + 1; return r; }
__attribute__((noinline)) int g49(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q <= pa; return r; }
__attribute__((noinline)) int g50(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = py < q; return r; }
int main(void) {
  printf("0 %d\n", g0());
  printf("1 %d\n", g1());
  printf("2 %d\n", g2());
  printf("3 %d\n", g3());
  printf("4 %d\n", g4());
  printf("5 %d\n", g5());
  printf("6 %d\n", g6());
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
  printf("25 %d\n", g25());
  printf("26 %d\n", g26());
  printf("27 %d\n", g27());
  printf("28 %d\n", g28());
  printf("29 %d\n", g29());
  printf("30 %d\n", g30());
  printf("31 %d\n", g31());
  printf("32 %d\n", g32());
  printf("33 %d\n", g33());
  printf("34 %d\n", g34());
  printf("35 %d\n", g35());
  printf("36 %d\n", g36());
  printf("37 %d\n", g37());
  printf("38 %d\n", g38());
  printf("39 %d\n", g39());
  printf("40 %d\n", g40());
  printf("41 %d\n", g41());
  printf("42 %d\n", g42());
  printf("43 %d\n", g43());
  printf("44 %d\n", g44());
  printf("45 %d\n", g45());
  printf("46 %d\n", g46());
  printf("47 %d\n", g47());
  printf("48 %d\n", g48());
  printf("49 %d\n", g49());
  printf("50 %d\n", g50());
  return 0; }

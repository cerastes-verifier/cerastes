#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; int z; };
struct In { int x; int y; };
struct Out { struct In i; int z; struct In j; int b[2]; };
struct W { char c; int a[2]; char d; long l; };

void f0_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px < py; CERASTES_CHECK(r == 1); }
void f0_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px < py; CERASTES_CHECK(r == 0); }
void f1_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py < px; CERASTES_CHECK(r == 1); }
void f1_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py < px; CERASTES_CHECK(r == 0); }
void f2_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px <= py; CERASTES_CHECK(r == 1); }
void f2_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px <= py; CERASTES_CHECK(r == 0); }
void f3_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px >= py; CERASTES_CHECK(r == 1); }
void f3_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px >= py; CERASTES_CHECK(r == 0); }
void f4_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= py; CERASTES_CHECK(r == 1); }
void f4_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= py; CERASTES_CHECK(r == 0); }
void f5_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < py; CERASTES_CHECK(r == 1); }
void f5_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < py; CERASTES_CHECK(r == 0); }
void f6_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 > py; CERASTES_CHECK(r == 1); }
void f6_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 > py; CERASTES_CHECK(r == 0); }
void f7_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 >= py; CERASTES_CHECK(r == 1); }
void f7_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 >= py; CERASTES_CHECK(r == 0); }
void f8_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 <= pz; CERASTES_CHECK(r == 1); }
void f8_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 <= pz; CERASTES_CHECK(r == 0); }
void f9_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 < pz; CERASTES_CHECK(r == 1); }
void f9_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 < pz; CERASTES_CHECK(r == 0); }
void f10_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 >= pz; CERASTES_CHECK(r == 1); }
void f10_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 3 >= pz; CERASTES_CHECK(r == 0); }
void f11_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 2 < pz; CERASTES_CHECK(r == 1); }
void f11_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 2 < pz; CERASTES_CHECK(r == 0); }
void f12_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > pa + 3; CERASTES_CHECK(r == 1); }
void f12_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > pa + 3; CERASTES_CHECK(r == 0); }
void f13_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > px; CERASTES_CHECK(r == 1); }
void f13_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz + 1 > px; CERASTES_CHECK(r == 0); }
void f14_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 <= pa; CERASTES_CHECK(r == 1); }
void f14_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 <= pa; CERASTES_CHECK(r == 0); }
void f15_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 < pa + 1; CERASTES_CHECK(r == 1); }
void f15_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = py + 1 < pa + 1; CERASTES_CHECK(r == 0); }
void f16_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 1 < pa + 2; CERASTES_CHECK(r == 1); }
void f16_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pa + 1 < pa + 2; CERASTES_CHECK(r == 0); }
void f17_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int *pe = pa + 3; int r = pe >= pa + 3; CERASTES_CHECK(r == 1); }
void f17_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int *pe = pa + 3; int r = pe >= pa + 3; CERASTES_CHECK(r == 0); }
void f18_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz >= pa + 3; CERASTES_CHECK(r == 1); }
void f18_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz >= pa + 3; CERASTES_CHECK(r == 0); }
void f19_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz > pa + 3; CERASTES_CHECK(r == 1); }
void f19_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = pz > pa + 3; CERASTES_CHECK(r == 0); }
void f20_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= pz; CERASTES_CHECK(r == 1); }
void f20_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 <= pz; CERASTES_CHECK(r == 0); }
void f21_1(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < pa + 1; CERASTES_CHECK(r == 1); }
void f21_0(void) { struct S s; int *px = &s.x; int *py = &s.y; int *pa = s.a; int *pz = &s.z; int r = px + 1 < pa + 1; CERASTES_CHECK(r == 0); }
void f22_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < iy; CERASTES_CHECK(r == 1); }
void f22_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < iy; CERASTES_CHECK(r == 0); }
void f23_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy < oz; CERASTES_CHECK(r == 1); }
void f23_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy < oz; CERASTES_CHECK(r == 0); }
void f24_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < jx; CERASTES_CHECK(r == 1); }
void f24_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < jx; CERASTES_CHECK(r == 0); }
void f25_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < jx; CERASTES_CHECK(r == 1); }
void f25_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ix < jx; CERASTES_CHECK(r == 0); }
void f26_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy + 1 <= oz; CERASTES_CHECK(r == 1); }
void f26_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = iy + 1 <= oz; CERASTES_CHECK(r == 0); }
void f27_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = jy + 1 <= ob; CERASTES_CHECK(r == 1); }
void f27_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = jy + 1 <= ob; CERASTES_CHECK(r == 0); }
void f28_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < ob; CERASTES_CHECK(r == 1); }
void f28_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz < ob; CERASTES_CHECK(r == 0); }
void f29_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz + 1 <= ob; CERASTES_CHECK(r == 1); }
void f29_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = oz + 1 <= ob; CERASTES_CHECK(r == 0); }
void f30_1(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ob + 2 > oz; CERASTES_CHECK(r == 1); }
void f30_0(void) { struct Out o; int *ix = &o.i.x; int *iy = &o.i.y; int *oz = &o.z; int *jx = &o.j.x; int *jy = &o.j.y; int *ob = o.b; int r = ob + 2 > oz; CERASTES_CHECK(r == 0); }
void f31_1(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x0 < y0; CERASTES_CHECK(r == 1); }
void f31_0(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x0 < y0; CERASTES_CHECK(r == 0); }
void f32_1(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 < x1; CERASTES_CHECK(r == 1); }
void f32_0(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 < x1; CERASTES_CHECK(r == 0); }
void f33_1(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 > x0; CERASTES_CHECK(r == 1); }
void f33_0(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 > x0; CERASTES_CHECK(r == 0); }
void f34_1(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 + 1 <= x1; CERASTES_CHECK(r == 1); }
void f34_0(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = y0 + 1 <= x1; CERASTES_CHECK(r == 0); }
void f35_1(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 < y1; CERASTES_CHECK(r == 1); }
void f35_0(void) { struct In v[2]; int *x0 = &v[0].x; int *y0 = &v[0].y; int *x1 = &v[1].x; int *y1 = &v[1].y; int r = x1 < y1; CERASTES_CHECK(r == 0); }
void f36_1(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 < r1; CERASTES_CHECK(r == 1); }
void f36_0(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 < r1; CERASTES_CHECK(r == 0); }
void f37_1(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 3 <= r1; CERASTES_CHECK(r == 1); }
void f37_0(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 3 <= r1; CERASTES_CHECK(r == 0); }
void f38_1(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 1 < r0 + 2; CERASTES_CHECK(r == 1); }
void f38_0(void) { int m[2][3]; int *r0 = m[0]; int *r1 = m[1]; int r = r0 + 1 < r0 + 2; CERASTES_CHECK(r == 0); }
void f39_1(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc < wd; CERASTES_CHECK(r == 1); }
void f39_0(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc < wd; CERASTES_CHECK(r == 0); }
void f40_1(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 <= wd; CERASTES_CHECK(r == 1); }
void f40_0(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 <= wd; CERASTES_CHECK(r == 0); }
void f41_1(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 < wd; CERASTES_CHECK(r == 1); }
void f41_0(void) { struct W w; char *wc = &w.c; char *wd = &w.d; int *wa = w.a; int r = wc + 1 < wd; CERASTES_CHECK(r == 0); }
void f42_1(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q <= pz; CERASTES_CHECK(r == 1); }
void f42_0(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q <= pz; CERASTES_CHECK(r == 0); }
void f43_1(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > pa; CERASTES_CHECK(r == 1); }
void f43_0(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > pa; CERASTES_CHECK(r == 0); }
void f44_1(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q >= pz; CERASTES_CHECK(r == 1); }
void f44_0(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q >= pz; CERASTES_CHECK(r == 0); }
void f45_1(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > px; CERASTES_CHECK(r == 1); }
void f45_0(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q > px; CERASTES_CHECK(r == 0); }
void f46_1(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q < pz; CERASTES_CHECK(r == 1); }
void f46_0(void) { struct S s; int *pa = s.a; int *pz = &s.z; int *px = &s.x; int *q = pa; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(3 - i) while (i < 3) { q++; i++; } int r = q < pz; CERASTES_CHECK(r == 0); }
void f47_1(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q > py; CERASTES_CHECK(r == 1); }
void f47_0(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q > py; CERASTES_CHECK(r == 0); }
void f48_1(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q >= py + 1; CERASTES_CHECK(r == 1); }
void f48_0(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q >= py + 1; CERASTES_CHECK(r == 0); }
void f49_1(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q <= pa; CERASTES_CHECK(r == 1); }
void f49_0(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = q <= pa; CERASTES_CHECK(r == 0); }
void f50_1(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = py < q; CERASTES_CHECK(r == 1); }
void f50_0(void) { struct S s; int *pa = s.a; int *py = &s.y; int *q = pa + 3; int i = 3; CERASTES_INVARIANT(0 <= i && i <= 3 && q == pa + i) CERASTES_DECREASES(i) while (i > 0) { q--; i--; } int r = py < q; CERASTES_CHECK(r == 0); }
int main(void) { return 0; }

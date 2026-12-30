#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; int z; };
void a0(void) { struct S s; int *px = &s.x; int *py = &s.y; CERASTES_CHECK(px + 2 < py); }
void a1(void) { struct S s; int *px = &s.x; int *py = &s.y; CERASTES_CHECK(py - 1 > px); }
void a2(void) { struct S s; int *px = &s.x; int *py = &s.y; CERASTES_CHECK(!(py - 1 <= px)); }
void a3(void) { struct S s; int *py = &s.y; int *pa = s.a; CERASTES_CHECK(py + 5 < pa); }
void a4(void) { struct S s; int *pa = s.a; int *pz = &s.z; CERASTES_CHECK(pa + 7 < pz); }
void a5(void) { struct S s; int *pa = s.a; int *pz = &s.z; CERASTES_CHECK(pz - 1 > pa + 2); }
void a6(void) { struct S s; int *pa = s.a; int *pz = &s.z; CERASTES_CHECK(&s.z - 1 > &s.a[2]); }
void a7(void) { struct S s; CERASTES_CHECK(&s.x + 2 < &s.y); }
void a8(void) { struct S s; int *px = &s.x; int *py = &s.y; CERASTES_CHECK(px - 3 < py); }
void a9(void) { struct S s; int *px = &s.x; int *pz = &s.z; CERASTES_CHECK(pz + 1 > px); }
void a10(void) { struct S s; int *px = &s.x; int *pz = &s.z; CERASTES_CHECK(pz + 2 > px); }
void a11(void) { struct S s; int *px = &s.x; int *py = &s.y; int k = 2; CERASTES_CHECK(px + k < py); }
void a12(int k) CERASTES_REQUIRES(k >= 2 && k < 100) { struct S s; int *px = &s.x; int *py = &s.y; CERASTES_CHECK(px + k < py); }
void need_c(int *p, int *q) CERASTES_REQUIRES(!!(p + 2 < q)) { }
void a13(void) { struct S s; need_c(&s.x, &s.y); }
void need_c2(int *p, int *q) CERASTES_REQUIRES(!(q - 1 <= p)) { }
void a14(void) { struct S s; need_c2(&s.x, &s.y); }
void a15(void)
{
    struct S s;
    int *px = &s.x;
    int *py = &s.y;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && !!(px + 2 < py))
    CERASTES_DECREASES(3 - i)
    while (i < 3) { i++; }
}
int main(void) { return 0; }

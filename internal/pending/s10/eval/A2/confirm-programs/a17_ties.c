#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
static int g;
CERASTES_PURE bool eq(const int *a, const int *b) { return a == b; }
int *t01(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r)) CERASTES_ENSURES(r, r == p); // L6 second clause
int *t02(int *p, int *q) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && r == q); // L7 another parameter
int *t03(int *p, int c) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (c || r == p)); // L8
int *t04(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (r != p ? 0 : 1)); // L9
int *t05(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && r - p == 0); // L10
int *t06(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && eq(r, p)); // L11
int *t07(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (uintptr_t)r == (uintptr_t)p); // L12
int *t08(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && cerastes_owns(*r) && r == &g); // L13
int *t09(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (r != p) == 0); // L14
int *t10(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && r == cerastes_old(p)); // L15
int *t11(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && &r[0] == &p[0]); // L16
int *t12(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && !(r < p) && !(p < r)); // L17
int *t13(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (r == p) == 1); // L18
int *t14(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && (r == p) > 0); // L19
int main(void)
{
    int x = 1;
    t01(&x); t02(&x, &x); t03(&x, 0); t04(&x); t05(&x); t06(&x); t07(&x); t08(); t09(&x); t10(&x); t11(&x); t12(&x); t13(&x); t14(&x);
    CERASTES_CHECK(x == 99);
    return 0;
}

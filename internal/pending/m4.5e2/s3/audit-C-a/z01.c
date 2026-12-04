// audit C-a items 1 and 9: the element atom at a constant zero is a plain range of one in this snapshot: a body may write p[0] and nothing else; the marked line must fail
#include <cerastes.h>
void set0(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns(p[0]) && p[0] == 7) { p[0] = 7; }
void set1(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns(p[0])) { p[1] = 7; }   // L4 must fail
int caller(void) { int a[2] = {1, 2}; set0(a); CERASTES_CHECK(a[0] == 7 && a[1] == 2); return a[0]; }

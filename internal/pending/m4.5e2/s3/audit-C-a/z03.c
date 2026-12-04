// audit C-a item 1: owns(p[0]) in the requires and owns(*p) in the ensures (a range of one against a cell): record the verdict
#include <cerastes.h>
void m11(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns(*p)) { (void)p; }
int caller(void) { int a[2] = {1, 2}; m11(a); return a[0]; }

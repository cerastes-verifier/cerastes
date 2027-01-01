#include <cerastes.h>
int f(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && *p == 1) CERASTES_ENSURES(r, cerastes_owns(*p) && r == *p)
{ int t = *p; *p = 2; return t; }
int main(void) { int x = 1; int r = f(&x); return r; }

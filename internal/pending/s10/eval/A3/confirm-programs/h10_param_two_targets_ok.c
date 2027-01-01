#include <cerastes.h>
void set9(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q)) { *q = 9; }
void g(int *p, int *a, int *b) CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && (p == a || p == b)) CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b)) { set9(p); }
int main(void) { int x = 1; int y = 2; g(&y, &x, &y); return 0; }

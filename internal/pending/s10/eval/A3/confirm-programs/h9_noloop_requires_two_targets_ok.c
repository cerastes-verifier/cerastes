#include <cerastes.h>
void set(int **h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(**h)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(**h) && *h == cerastes_old(*h)) { **h = 9; }
void g(int **pp, int *a, int *b) CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(*a) && cerastes_owns(*b) && (*pp == a || *pp == b)) CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(*a) && cerastes_owns(*b)) { set(pp); }
int main(void) { int x = 1; int y = 2; int *p = &y; g(&p, &x, &y); return 0; }

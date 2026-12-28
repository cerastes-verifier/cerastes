#include <cerastes.h>
int f(int *a) CERASTES_ENSURES(r, r == 8) { int g[3] = {1, 2, 3}; return (int)sizeof(__typeof__(cerastes_unfolding(1, g))); }
int main(void) CERASTES_ENSURES(r, r == 8) { int y = 0; return f(&y); }

#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(*(1 ? (void *)(0 && n) : (int *)0)))) { return 4; }

#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int (*)[4]));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int (*)[sizeof(*(1 ? (void *)(0 && n) : (int *)0))])) { return 8; }

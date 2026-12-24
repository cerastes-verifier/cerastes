#include <cerastes.h>
int f(int x) [[cerastes::requires(x > 0)]] { return x; }
int g(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#ifdef MAIN
#include <stdio.h>
int main(void) { printf("%d\n", g()); }
#endif

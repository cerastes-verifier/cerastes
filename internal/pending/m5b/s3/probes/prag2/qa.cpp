#include <cerastes.h>
#define V 1
int f(int x) CERASTES_REQUIRES(x > 0
#pragma push_macro("V")
) { return x; }
#undef V
#define V 2
#pragma pop_macro("V")
int g(void) CERASTES_ENSURES(r, r == 1) { return V; }
#ifdef MAIN
#include <stdio.h>
int main(void) { printf("%d\n", g()); }
#endif

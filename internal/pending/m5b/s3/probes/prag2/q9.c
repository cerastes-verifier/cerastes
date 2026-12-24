#include <cerastes.h>
#define V 1
#pragma push_macro("V")
#undef V
#define V 2
int f(int x) CERASTES_REQUIRES(x > 0
#pragma pop_macro("V")
) { return x; }
int g(void) CERASTES_ENSURES(r, r == 2) { return V; }
#ifdef MAIN
#include <stdio.h>
int main(void) { printf("%d\n", g()); }
#endif

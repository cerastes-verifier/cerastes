#include <cerastes.h>
#include <stddef.h>
struct holder { int a; int k; };
CERASTES_PURE bool g(struct holder *h) { h->k = 5; return true; }
int f(int x) CERASTES_ENSURES(r, r == x) { return x; }

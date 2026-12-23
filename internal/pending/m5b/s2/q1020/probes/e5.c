#include <cerastes.h>
#define ID(...) __VA_ARGS__
int f(int x) CERASTES_NOT_INVALIDATING CERASTES_ENSURES(r, r == x) { return x; }
int h(void) CERASTES_ENSURES(r, r == 3) { int CERASTES_UNINIT (y); int v CERASTES_UNINIT; y = 3; return y; }

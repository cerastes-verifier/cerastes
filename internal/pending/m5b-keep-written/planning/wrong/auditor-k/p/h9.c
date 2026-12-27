#include <assert.h>
#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { assert(n == 1); int b[sizeof(int) + 1] = {}; b[0] = 1; return n; }
int main(void) { return f(1); }

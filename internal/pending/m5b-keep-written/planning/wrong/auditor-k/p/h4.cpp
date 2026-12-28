#include <cerastes.h>
#define P2(a, b) a##b
#define P1(a, b) P2(a, b)
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { (void)sizeof(int[P1(__builtin_const, ant_p)(3) ? 3 : 4]); return n; }
int main() { return f(1); }

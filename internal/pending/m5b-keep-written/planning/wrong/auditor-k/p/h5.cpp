#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1 && __builtin_constant_p(3)) CERASTES_ENSURES(r, r == 1) { return n; }
int main() { return f(1); }

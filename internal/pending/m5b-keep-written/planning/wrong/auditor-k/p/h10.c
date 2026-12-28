#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { static_assert(__builtin_constant_p(3)); return n; }
int main(void) { return f(1); }

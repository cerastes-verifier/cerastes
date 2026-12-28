#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { if (__builtin_\
constant_p(n)) { n = 1; } return n; }
int main() { return f(1); }

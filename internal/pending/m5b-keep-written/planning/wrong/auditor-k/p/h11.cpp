#include <cerastes.h>
struct P { int x; int y; };
int g(P p) CERASTES_REQUIRES(p.x == 1) CERASTES_ENSURES(r, r == 1) { return p.x; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return g({n, 2}); }
int main() { return f(1); }

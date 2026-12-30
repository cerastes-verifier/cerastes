#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, forall([](int i, int c, cerastes::seq<int> s) { return c == 1; }, n, cerastes::seq<int>(n))) { return 1; }

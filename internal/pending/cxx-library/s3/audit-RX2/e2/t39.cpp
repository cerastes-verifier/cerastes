#include <compare>
#include <vector>
#include <cerastes.h>
struct Q { int greater; int less; }; int h(int less, int greater) { return less < greater && greater > 3 ? 1 : 0; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

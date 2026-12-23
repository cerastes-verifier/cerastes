#include <cerastes.h>
[[cerastes::pure]] int one(int x);
[[cerastes::pure]] int one(int x), two(int x);
int one(int x) { return x; }
int two(int x) { return x + x; }
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(two(x) == 2 && one(x) == 1) { return x; }

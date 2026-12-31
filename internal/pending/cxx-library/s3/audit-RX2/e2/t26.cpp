#include <set>
#include <cerastes.h>
struct Less { int k; }; using S = std::set<int, Less>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

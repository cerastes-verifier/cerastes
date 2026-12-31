#include <vector>
#include <cerastes.h>
struct point { int x; }; typedef std::vector<point> A; int g(struct point* point) CERASTES_REQUIRES(point == nullptr) { return 0; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

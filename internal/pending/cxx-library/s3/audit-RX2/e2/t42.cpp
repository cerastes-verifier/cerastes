#include <vector>
#include <cerastes.h>
struct point { int x; }; struct point mk(int x); typedef std::vector<point> A; int g(int point) { return point; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

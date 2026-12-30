#include <vector>
#include <map>
#include <string>
#include <utility>
#include <cerastes.h>
struct point { int x; }; int g(struct point* point) CERASTES_REQUIRES(point == nullptr) { return 0; } typedef std::vector<point> V; int h(V* v) CERASTES_REQUIRES(v == nullptr) { return 1; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

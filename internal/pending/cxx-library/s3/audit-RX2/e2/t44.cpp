#include <vector>
#include <cerastes.h>
enum color { red }; typedef std::vector<color> A; struct car { int color; }; typedef std::vector<car> B;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

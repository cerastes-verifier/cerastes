#include <vector>
#include <cerastes.h>
struct data { int v; };
typedef std::vector<data> Rows;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

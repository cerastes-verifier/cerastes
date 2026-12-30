#include <vector>
#include <locale>
#include <cerastes.h>
struct id { int v; };
typedef std::vector<id> Rows;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

#include <vector>
#include <cerastes.h>
struct K { int x; };
typedef std::vector<K> keys;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }

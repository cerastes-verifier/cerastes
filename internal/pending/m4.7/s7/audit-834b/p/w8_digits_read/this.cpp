#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) CERASTES_REQUIRES(x == 0) { return x + std::numeric_limits<int>::digits; }
int main() { return gx; }

#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { static_assert(std::numeric_limits<int>::max() == INT_MAX); return x; }
int main() { return gx; }

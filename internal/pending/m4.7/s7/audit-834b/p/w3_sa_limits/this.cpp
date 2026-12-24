#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { static_assert(std::numeric_limits<int>::digits == 31); return x; }
int main() { return gx; }

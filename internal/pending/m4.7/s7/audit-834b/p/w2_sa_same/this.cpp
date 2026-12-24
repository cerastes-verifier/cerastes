#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { static_assert(std::is_same_v<int, int>); return x; }
int main() { return gx; }

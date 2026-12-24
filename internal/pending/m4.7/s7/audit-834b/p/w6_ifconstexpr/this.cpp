#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { if constexpr (std::is_same_v<int, long>) return 1; else return x; }
int main() { return gx; }

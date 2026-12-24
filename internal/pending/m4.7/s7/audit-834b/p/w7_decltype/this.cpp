#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { std::remove_reference_t<decltype(gx)> y = x; return y; }
int main() { return gx; }

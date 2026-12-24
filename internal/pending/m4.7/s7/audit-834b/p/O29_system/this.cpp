#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
#include <type_traits>
[[cerastes::pure]] int f(int x) { return x + std::integral_constant<int, 3>::value + std::is_same_v<int, int>; }
int main() { return 0; }

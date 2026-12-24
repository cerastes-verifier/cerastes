#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
static const int KK = std::integral_constant<int, 7>::value;
[[cerastes::pure]] int peek(int x) { return x + KK; }
int main() { return 0; }

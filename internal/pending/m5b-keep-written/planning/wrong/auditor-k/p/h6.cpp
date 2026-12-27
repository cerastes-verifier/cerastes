#include <type_traits>
#include <cerastes.h>
template <int N> struct Tag;
using T = Tag<std::is_constant_evaluated() ? 1 : 2>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { T* p {nullptr}; (void)p; return n; }
int main() { return f(1); }

#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct Node { int v; };
typedef std::pair<Node, long> e7; typedef std::type_identity_t<long> e8; typedef std::type_identity<long> e9; typedef std::type_identity_t<int(long)> e10;
typedef std::type_identity_t<void()> e11; typedef std::type_identity_t<void() noexcept> e12;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 16) { { typedef decltype(k) value_type; } typedef long value_type; return (int)sizeof(std::pair<int, value_type>); }

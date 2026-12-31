#include <utility>
#include <type_traits>
#include <functional>
#include <cerastes.h>
struct SC { const int c; };
struct Node { int v; };
typedef std::pair<short, char> e6;
template <> struct std::hash<Node> { char a[sizeof(pair<short, common_type_t<is_trivial<SC>, true_type, char>>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::hash<Node>); }

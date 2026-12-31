#include <utility>
#include <type_traits>
#include <memory>
#include <functional>
#include <cerastes.h>
extern "C" long imaxabs(long);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
typedef std::pointer_traits<int*>::rebind<int> e7; typedef std::pointer_traits<int*>::rebind<char> e8;
struct Node { int v; };
template <> struct std::hash<Node> { int z; typedef remove_const_t<conditional_t<noexcept(imaxabs(k)), int, char>> T; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::hash<Node>::T); }

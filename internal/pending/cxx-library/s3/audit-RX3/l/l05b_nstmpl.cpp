#include <bitset>
#include <type_traits>
#include <utility>
#include <vector>
#include <cerastes.h>
struct SC { const int c; }; struct loc { int x; };
typedef std::is_trivial<SC> tr; typedef std::bitset<0> b0; typedef std::bitset<1> b1;
namespace app { template <int k, class T> struct P { T t; }; auto g(tr loc) -> P<Node{1}[0], std::bitset<loc>>; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return 8; }

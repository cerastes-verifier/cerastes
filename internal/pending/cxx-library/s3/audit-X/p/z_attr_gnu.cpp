#include <utility>
#include <type_traits>
#include <chrono>
#include <vector>
#include <cerastes.h>
struct Node { int v; };
typedef std::pair<Node, long> e7;
long k;
namespace [[]] std { namespace chrono { typedef pair<Node, decltype(k)> QQ; } }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 16) { return (int)sizeof(std::chrono::QQ); }

#include <utility>
#include <type_traits>
#include <chrono>
#include <vector>
#include <cerastes.h>
struct Node { int v; };
typedef std::pair<Node, long> e7;
long k;
using namespace std;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { int duration = 5; return duration < 10 && n > 0 ? 1 : 0; }

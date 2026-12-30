#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct release { int r; };
namespace q { using std::memory_order::release;
typedef std::array<char, int(release)> V; }
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 3) { return (int)sizeof(V); }

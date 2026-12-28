#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
int G {0};
struct S { int a; int b[4]; };
int g(int a, int b = (int)sizeof(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : G++])0)[0][0])) CERASTES_REQUIRES(a == 1) CERASTES_ENSURES(r, r == 1) { (void)b; return a; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int r = g(1); (void)r; return n + G;
}
int main() { return f(1); }

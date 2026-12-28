#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
int G {0};
struct S { int a; int b[4]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const int k = 3; (void)sizeof(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : n++])0)[k - 3][0]); return n;
}
int main() { return f(1); }

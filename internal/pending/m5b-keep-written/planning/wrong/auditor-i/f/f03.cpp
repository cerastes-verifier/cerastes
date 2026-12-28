#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
int G {0};
struct S { int a; int b[4]; };
int h(int* p) CERASTES_REQUIRES(false) { *p = 1; return 3; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : *(volatile int*)nullptr])0)[0][0]); return n;
}
int main() { return f(1); }

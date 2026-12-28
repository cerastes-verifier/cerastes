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
  if (int q = (int)sizeof(((int (*)[n++])0)[0][0]); q > 0) { return n; } return n;
}
int main() { return f(1); }

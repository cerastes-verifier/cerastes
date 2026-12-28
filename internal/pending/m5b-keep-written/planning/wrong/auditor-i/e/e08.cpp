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
  int x = _Generic(((int (*)[n++])0)[0][0], int: 1, default: 2); (void)x; return n;
}
int main() { return f(1); }

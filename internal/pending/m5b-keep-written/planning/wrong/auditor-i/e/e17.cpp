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
  extern int g(int = (int)sizeof(((int (*)[G++])0)[0][0])); (void)0; return n + G;
}
int main() { return f(1); }

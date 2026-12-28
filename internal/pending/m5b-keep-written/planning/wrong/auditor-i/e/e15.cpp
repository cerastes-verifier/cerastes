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
  struct L { int m(int k) { return (int)sizeof(((int (*)[k++])0)[0][0]) - 4 + k; } }; L l; return l.m(1) - 1 + n - 0;
}
int main() { return f(1); }

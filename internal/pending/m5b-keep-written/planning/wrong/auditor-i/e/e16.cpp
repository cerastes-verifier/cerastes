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
  int y = 0; int& q = y; (void)sizeof(((int (*)[q++ + 1])0)[0][0]); return n + y;
}
int main() { return f(1); }

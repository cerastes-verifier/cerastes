#include <cerastes.h>
struct S { int a[2]; bool ok; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 4)
{
  constexpr S s {{1, 2}, true}; const S t = {{3, 4}, false}; return t.a[1];
}
int main() { return f(1) == 4 ? 0 : 1; }

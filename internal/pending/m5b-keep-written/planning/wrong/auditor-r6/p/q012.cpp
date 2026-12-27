#include <cerastes.h>
struct P{int x;int y;}; struct T{int a[2]; P p;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  T t = {
    {},
    {1, 2}
  }; return t.a[0];
}
int main() { return f(1); }

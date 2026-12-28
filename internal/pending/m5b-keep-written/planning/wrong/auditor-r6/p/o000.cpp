#include <cerastes.h>
struct P{int x;int y;}; struct T{P p; int z;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  T t = {
    {},
    3
  }; return t.p.x + t.z;
}
int main() { return f(1); }

#include <cerastes.h>
struct P{int x;int y;}; struct T{struct P p; int z;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct T t = {
    .p = {0},
    .z = 0,
  }; return t.z;
}
int main(void) { return f(1); }

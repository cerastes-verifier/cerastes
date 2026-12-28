#include <cerastes.h>
struct P{int x;int y;}; struct T{struct P p; int z;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct T t = {0}; struct T u = {.z = 3}; struct T v = {{0}, 4}; return t.z + u.z + v.z;
}
int main(void) { return f(1); }

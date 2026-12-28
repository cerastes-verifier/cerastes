#include <cerastes.h>
struct P{int x;int y;}; struct T{P p; int z;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  T t = {.p = {.x = 1},
    .z = {}}; return t.z;
}
int main() { return f(1); }

#include <cerastes.h>
#define EMPTY {}
struct P{int x;int y;}; struct T{P p; int z;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  T t = {EMPTY, 3}; return t.p.x;
}
int main() { return f(1); }

#include <cerastes.h>
struct P { int x; int y[2]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  struct P p = {.x = 1, .y = {[1] = 5}}; struct P z = {0}; return p.y[1] + z.x;
}
int main(void) { return f(1) == 5 ? 0 : 1; }

#include <cerastes.h>
struct P{int x;int y;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct P p = (struct P){0}; p = (struct P){1, 0}; p = (struct P){.y = 0}; p = (struct P){}; return p.x;
}
int main(void) { return f(1); }

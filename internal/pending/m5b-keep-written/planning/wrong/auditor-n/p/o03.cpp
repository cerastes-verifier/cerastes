#include <cerastes.h>
struct P { int x; int y; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 10)
{
  P p {}; p.x = 3; P q {1, 2}; P r2 = {.x = 4, .y = 5}; return p.x + p.y + q.y + r2.y;
}
int main() { return f(1) == 10 ? 0 : 1; }

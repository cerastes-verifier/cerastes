#include <cerastes.h>
struct Q{int x;}; struct P : Q {int y;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P p{{1}, 2}; P q{}; P r{{}, 2}; return p.x + q.y + r.x;
}
int main() { return f(1); }

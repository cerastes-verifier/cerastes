#include <cerastes.h>
struct P{int x;int* y;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P p = {
    1,
    {}}; return p.x;
}
int main() { return f(1); }

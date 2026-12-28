#include <cerastes.h>
struct P{int x; int* q; bool b; char c;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P p; p = P{
    0,
    nullptr,
    false,
    'c'}; return p.x;
}
int main() { return f(1); }

#include <cerastes.h>
struct P{int x; int* q; bool b; char c;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P p = {0, nullptr, false, '\0'}; P r{0, 0, 0, 0}; return p.x + r.x;
}
int main() { return f(1); }

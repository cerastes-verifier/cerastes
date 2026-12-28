#include <cerastes.h>
struct S{int a; bool b; char c; long d; int* e;}; int g(S s) { return s.a; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g({0, false, 0, 0, 0}) + g(S{0, false, 0, 0, 0}) + g(S{1, true, 'x', 5, nullptr});
}
int main() { return f(1); }

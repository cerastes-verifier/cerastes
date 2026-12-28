#include <cerastes.h>
struct S{int a; int b;}; S g() { return {1, 2}; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g().a;
}
int main() { return f(1); }

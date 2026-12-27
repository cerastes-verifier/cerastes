#include <cerastes.h>
struct S{int a = 5; int b{}; int c = {}; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  S s; return s.a;
}
int main() { return f(1); }

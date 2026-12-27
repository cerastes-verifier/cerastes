#include <cerastes.h>
struct S{int a = 5; int b{}; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  S s{.a = 3}; return s.a;
}
int main() { return f(1); }

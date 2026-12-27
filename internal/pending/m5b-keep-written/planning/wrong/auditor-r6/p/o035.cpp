#include <cerastes.h>
struct S{int a; int b; int* p; S() : a{5}, b{}, p{} {} };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  S s; return s.a;
}
int main() { return f(1); }

#include <cerastes.h>
enum class E { A, B = 5, C }; struct S { E e = E::B; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  S s; return s.e == E::B;
}
int main() { return f(1); }

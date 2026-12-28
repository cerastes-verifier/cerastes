#include <cerastes.h>
enum class E { A, B = 5, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr E a[2] = {E::B, E::A}; return a[0] == E::B;
}
int main() { return f(1); }

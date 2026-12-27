#include <cerastes.h>
enum class E { A, B = 5, C, D = B, F = 'x' };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr E e = E::B; constexpr E g{}; constexpr E h = E::F; return e == E::D && g == E::A && h == E::F;
}
int main() { return f(1); }

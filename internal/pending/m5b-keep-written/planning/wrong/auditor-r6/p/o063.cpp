#include <cerastes.h>
enum class E { A, B = 5, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  E e{}; E f{5}; E g = E(); return e == E::A && g == E::A;
}
int main() { return f(1); }

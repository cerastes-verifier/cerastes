#include <cerastes.h>
enum class E { A, B = 5, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  E e = E::B; switch (e) { case E::A: return 1; case E::B: return 2; case E::C: return 3; } return 0;
}
int main() { return f(1); }

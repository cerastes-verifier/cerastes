#include <cerastes.h>
enum class E : unsigned char { A = 1, B = 1 << 3, C = A | B };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch ((E)n) { case E::A: return 1; case E::B: return 2; case E::C: return 3; } return 0;
}
int main() { return f(1); }

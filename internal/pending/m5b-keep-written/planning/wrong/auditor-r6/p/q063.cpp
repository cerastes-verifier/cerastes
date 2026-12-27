#include <cerastes.h>
enum class LongName { A, B };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  using LN = LongName; switch ((LN)n) { case LN::A: return 1; case LN::B: return 2; } return 0;
}
int main() { return f(1); }

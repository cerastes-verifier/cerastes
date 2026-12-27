#include <cerastes.h>
enum class E { A, B };
#define E_CASE(x) case E::x
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch ((E)n) { E_CASE(A): return 1; E_CASE(B): return 2; } return 0;
}
int main() { return f(1); }

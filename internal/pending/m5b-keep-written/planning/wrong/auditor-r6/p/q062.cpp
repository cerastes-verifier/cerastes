#include <cerastes.h>
namespace a::b { enum class E { A, B }; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch ((a::b::E)n) { case a::b::E::A: return 1; case ::a::b::E::B: return 2; } return 0;
}
int main() { return f(1); }

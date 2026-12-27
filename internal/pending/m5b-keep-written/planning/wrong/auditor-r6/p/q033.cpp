#include <cerastes.h>
#define A 3
#define B (4)
#define C 0x5
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case A: return 1; case B: return 2; case C: return 3; default: return 0; }
}
int main() { return f(1); }

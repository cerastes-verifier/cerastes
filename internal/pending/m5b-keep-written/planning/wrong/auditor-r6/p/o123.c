#include <cerastes.h>
enum E {A, B = 5, C};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case A: return 1; case B: return 2; case C: return 3; case 'c': return 9; } return 0;
}
int main(void) { return f(1); }

#include <cerastes.h>
enum E { A, B = 5, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int e = n; switch (e) { case A: return 1; case B: return 2; case C: return 3; } return 0;
}
int main() { return f(1); }

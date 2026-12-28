#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x = 0; { using namespace std; } for (int i = 0; i < 0; ++i) CERASTES_INVARIANT(i >= 0) CERASTES_DECREASES(10 - i) { x = 0; } return x;
}
int main() { return f(1); }

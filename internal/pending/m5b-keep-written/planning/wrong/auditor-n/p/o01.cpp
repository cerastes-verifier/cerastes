#include <cerastes.h>
enum Color { Red, Green = 5, Blue };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 6)
{
  Color c = Blue; switch (c) { case Red: return 0; case Green: return 1; case Blue: return 6; } return 9;
}
int main() { return f(1) == 6 ? 0 : 1; }

#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 3)
{
  constexpr int x = (int)sizeof(char[2]) + 1; return x;
}
int main(void) { return f(1); }

#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x = 0; int y = 0u; long l = 0; unsigned long ul = 0UL; long long ll = 0LL; x = '\0'; return x + y;
}
int main(void) { return f(1); }

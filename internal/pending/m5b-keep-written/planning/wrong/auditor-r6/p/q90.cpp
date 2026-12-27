#include <cerastes.h>
#define INIT {}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int x = INIT; return x;
}
int main() { return f(1); }

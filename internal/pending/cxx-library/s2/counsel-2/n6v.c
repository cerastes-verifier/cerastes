#include <cerastes.h>
#include <stdlib.h>
int f(void) CERASTES_ENSURES(r, r == 2)
{
  int abs = 0;
  {
#include <vlibc/stdlib.h>
    if (abs) return 1;
  }
  return 2;
}
int main(void) { return f(); }

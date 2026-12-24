#include <cerastes.h>
int five(void)
  CERASTES_ENSURES(r, r == 5)
{
  return 5;
}
int main(void)
{
  register int b __asm__("eax") = 2;
  five();
  CERASTES_CHECK(b == 2);
  return b == 2 ? 0 : 1;
}

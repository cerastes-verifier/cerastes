#include <cerastes.h>
int main(void)
{
  register int a __asm__("ebx") = 1;
  register int b __asm__("ebx") = 2;
  CERASTES_CHECK(a == 1);
  return a == 1 ? 0 : 1;
}

#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == -1)
{
  char s[] = u8"\xff";
  return s[0];
}
int main(void) { return f() == -1 ? 0 : 1; }

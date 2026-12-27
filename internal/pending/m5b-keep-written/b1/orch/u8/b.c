#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == -1)
{
  const char *p = (const char *)u8"\xff";
  if (p[0] < 0) return -1;
  return 1;
}
int main(void) { return f() == -1 ? 0 : 1; }

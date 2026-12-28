#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == -1)
{
  if (u8"\xff"[0] < 0) return -1;
  return 1;
}
int main(void) { return f() == -1 ? 0 : 1; }

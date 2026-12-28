#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == -1)
{
  auto x = *u8"\xff";
  return x;
}
int main(void) { return f() == -1 ? 0 : 1; }

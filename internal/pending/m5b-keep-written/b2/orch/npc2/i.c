#include <cerastes.h>
int f(int c, int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && r == 4)
{
  auto q = c ? (void *)(int)(float)0 : p;
  return (int)sizeof(*q);
}
int main(void) { int x = 1; return f(0, &x); }

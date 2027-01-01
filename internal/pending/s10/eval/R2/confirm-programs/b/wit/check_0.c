#include <cerastes.h>
struct S { int v; };
int main(void)
{
  int x = 0;
  CERASTES_CHECK(((struct S){x++}).v == 0);
  return x;
}

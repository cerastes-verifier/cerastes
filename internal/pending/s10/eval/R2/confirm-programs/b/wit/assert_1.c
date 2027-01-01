#include <cerastes.h>
#include <assert.h>
struct S { int v; };
int main(void)
{
  int x = 0;
  assert(((struct S){x++}).v == 0);
  CERASTES_CHECK(x == 1);
  return x - 1;
}

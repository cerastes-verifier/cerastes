#include <cerastes.h>
#include <stddef.h>
void f(void)
{
  int *p = NULL;
  int *q = NULL;
  CERASTES_CHECK(!(p <= q));
}

#include <cerastes.h>
#include <stddef.h>
void f(void)
{
  int x = 0;
  int *p = &x;
  int *q = NULL;
  CERASTES_CHECK(!(p <= q));
}
void g(void)
{
  int x = 0;
  int *p = &x;
  int *q = NULL;
  CERASTES_CHECK(p <= q);
}
void h(void)
{
  int x = 0;
  int *p = &x;
  int *q = NULL;
  CERASTES_CHECK(q <= p);
}

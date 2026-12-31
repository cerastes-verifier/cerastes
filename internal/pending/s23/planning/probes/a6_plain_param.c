#include <cerastes.h>
#include <stddef.h>
int is_set(const int *p)
    CERASTES_ENSURES(r, (r != 0) == (p != NULL))
{
  CERASTES_CHECK(p != NULL || p == NULL);
  return p != NULL;
}
void caller(void)
{
  int *q = NULL;
  {
    int y = 1;
    q = &y;
  }
  (void)is_set(q);
}

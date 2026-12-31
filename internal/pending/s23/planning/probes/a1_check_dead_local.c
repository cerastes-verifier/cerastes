#include <cerastes.h>
#include <stddef.h>
void f(void)
{
  int *p = NULL;
  {
    int y = 1;
    p = &y;
  }
  CERASTES_CHECK(p != NULL);
}

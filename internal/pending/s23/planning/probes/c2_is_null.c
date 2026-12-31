#include <cerastes.h>
#include <stddef.h>
int is_null(const int *p)
    CERASTES_ENSURES(r, (r != 0) == (p == NULL))
{
  return p == NULL;
}

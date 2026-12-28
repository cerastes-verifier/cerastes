#include <stddef.h>
#include <cerastes.h>
int *f(void)
    CERASTES_ENSURES(r, r == NULL)
{
  return (int *)(sizeof(__func__) - 2);
}

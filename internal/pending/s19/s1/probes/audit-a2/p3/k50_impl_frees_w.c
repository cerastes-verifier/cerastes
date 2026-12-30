#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
{
  free(a);
}

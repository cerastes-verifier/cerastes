#include <cerastes.h>
#include <stdlib.h>
void set(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
void f(void)
{
  int* p = (int*)malloc(sizeof(int));
  if (p == NULL) { abort(); }
  *p = 1;
  set(p);
  free(p);
  set(p);
}

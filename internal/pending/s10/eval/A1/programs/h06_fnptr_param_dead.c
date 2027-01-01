// H06: the same through a function-pointer parameter
#include <cerastes.h>
#include <stdlib.h>
int id(int *q)
{
  return 0;
}
int apply(int (*f)(int *), int *p)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_REQUIRES(p != NULL && cerastes_owns_block(p))
{
  free(p);
  return f(p);
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  return apply(id, p);
}

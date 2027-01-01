// H06: a freed pointer passed as an argument through a function pointer
#include <cerastes.h>
#include <stdlib.h>
int id(int *q)
{
  return 0;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int (*f)(int *) = id;
  free(p);
  return f(p);
}

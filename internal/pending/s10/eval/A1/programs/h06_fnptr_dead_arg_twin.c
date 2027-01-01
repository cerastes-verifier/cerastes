// H06 twin: the direct call: must be `lifetime`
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
  free(p);
  return id(p);
}

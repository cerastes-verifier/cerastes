#include <cerastes.h>
#include <stdlib.h>
struct B { int k; int a[2]; };
int main(void)
{
  struct B *s = (struct B *)malloc(sizeof(struct B));
  if (s == NULL) {
    return 0;
  }
  int *q = &s->a[1];
  int r = (&s->a[(free(s), 0)] < q);
  return r - 1;
}

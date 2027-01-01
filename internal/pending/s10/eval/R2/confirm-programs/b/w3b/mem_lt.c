#include <cerastes.h>
#include <stdlib.h>
struct B { int k; int a[2]; };
int main(void)
{
  struct B *s = (struct B *)malloc(sizeof(struct B));
  if (s == NULL) {
    return 0;
  }
  int r = (&s->a[0] < &s->a[(free(s), 1)]);
  return r - 1;
}

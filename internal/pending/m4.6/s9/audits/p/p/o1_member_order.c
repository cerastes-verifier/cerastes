#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct S { char a; char b; };

char *later(struct S *s, char *p)
    CERASTES_ENSURES(r, p < r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct S s = {0, 0};
  char *q = later(&s, &s.a);
  CERASTES_CHECK(q != &s.b);
  return 0;
}

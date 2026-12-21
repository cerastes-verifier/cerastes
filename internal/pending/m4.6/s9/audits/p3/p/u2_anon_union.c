#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct S { union { char *a; char *b; }; };
void g2(struct S *p, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->a == a && p->b == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct S s; s.a = NULL; g2(&s, &x[1], &y[0]);
  return 1;
}

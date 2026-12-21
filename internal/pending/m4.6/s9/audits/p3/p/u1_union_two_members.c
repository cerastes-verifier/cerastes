#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct S { union { char *a; char *b; } u; };
void g2(struct S *p, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->u.a == a && p->u.b == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct S s; s.u.a = NULL; g2(&s, &x[1], &y[0]);
  return 1;
}

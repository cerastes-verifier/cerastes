/* A conditional over `*r` beside one covering leaf: the lowering writes `res.f`, no routed read (scripts/test_lint_viper.py, S16RoutedReadLeafCountTests). */
#include <cerastes.h>
#include <stdlib.h>
struct one { int a; char b; };
int *make(CERASTES_OWNING struct one *s, int c)
    CERASTES_REQUIRES(s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, (c ? 1 : *r) == 5);
void use(void)
{
  struct one v = {0, 0};
  int *q = make(&v, 0);
}

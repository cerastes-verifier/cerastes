#include <cerastes.h>
#include <stddef.h>
struct O {
  CERASTES_OWNING int *q;
  int k;
};
void so(struct O *)
{
  (void)0;
}
void ok(struct O *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  so(p);
  so(NULL);
}
struct O *back(struct O *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == p)
{
  return p;
}

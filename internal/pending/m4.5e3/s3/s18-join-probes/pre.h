#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct P {
  int x;
  int y;
};
CERASTES_PURE bool x_nonneg(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x >= 0;
}
CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}
CERASTES_PURE bool x_or(int k, const struct P *p, int m, int v)
{
  return !(0 <= k && k < m) || p[k].x >= 0 || v > 0;
}
#define LISTS CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) \
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
#define GIVES CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n)) \
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
#define STEP CERASTES_UNFOLD(cerastes_owns_block(o)); o->value = 3; CERASTES_FOLD(cerastes_owns_block(o))

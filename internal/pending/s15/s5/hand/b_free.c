#include <cerastes.h>
#include <stdlib.h>

struct item {
  int id;
  int count;
};

struct item *make(int id)
    CERASTES_ENSURES(r, r == 0 || (cerastes_owns(*r) && cerastes_owns_block(r) && r->id == id))
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == 0)
    return 0;
  p->id = id;
  p->count = 0;
  return p;
}

void destroy(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_block(p))
{
  free(p);
}

int main(void)
{
  struct item *p = make(7);
  if (p == 0)
    return 0;
  destroy(p);
  return 0;
}

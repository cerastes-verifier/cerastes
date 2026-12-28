#include <cerastes.h>
#include <stdlib.h>

struct item {
  int id;
  int count;
};

void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == cerastes_old(p->count) + 1 && p->id == cerastes_old(p->id))
{
  p->count = p->count + 1;
}

int on_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct item s = {1, 2};
  bump(&s);
  CERASTES_CHECK(s.id == 1 && s.count == 3);
  return s.id;
}

int on_heap(void)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == 0)
    return 0;
  p->id = 1;
  p->count = 2;
  bump(p);
  int r = p->id;
  free(p);
  return r;
}

int main(void)
{
  on_local();
  on_heap();
  return 0;
}

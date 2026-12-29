#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct key {
  const int a;
  const int b;
};

static void ranges(struct key *p, struct key *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1) && cerastes_owns_range(q, 1))
    CERASTES_ENSURES(cerastes_owns_range(p, 1) && cerastes_owns_range(q, 1))
{
  (void)p;
  (void)q;
}

int main(void)
{
  struct key *p = (struct key *)malloc(sizeof(struct key));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->a = 1;
  *(int *)&p->b = 2;
  ranges(p, p);
  free(p);
  return 0;
}

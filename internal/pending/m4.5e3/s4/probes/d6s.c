#include <cerastes.h>
#include <stddef.h>
struct table { int len; int val[4]; };
struct holder { struct table *q; };
void needs(const struct table *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->val[2] > 0)
    CERASTES_ENSURES(cerastes_reads(*p));
void gives(struct table *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->val[2] > 0);
void d06s(struct holder *h, struct holder *k)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->q) && cerastes_owns(*k) && cerastes_owns(*k->q))
    CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->q) && cerastes_owns(*k) && cerastes_owns(*k->q))
{
  gives(h->q);
  needs(h->q);
  needs(k->q); // <- L17 precondition
}

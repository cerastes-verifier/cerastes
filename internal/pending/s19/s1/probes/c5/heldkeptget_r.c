#include <cerastes.h>
#include <stddef.h>
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void look_keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void f(void)
{
  (void)"x"[0];
  int *g = get();
  int *h = get();
  look_keep(g);
  look_keep(h);
  look_keep(g);
}

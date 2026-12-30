#include <cerastes.h>
#include <stddef.h>
static const int LK[2] = {1, 2};
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void take(int* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

void where(int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int lc = LK[0]; (void)lc;

  int* g = get();
  take(p);
  (void)g;
}

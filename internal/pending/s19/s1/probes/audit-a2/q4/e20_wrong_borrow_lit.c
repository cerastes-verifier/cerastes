#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void take(int* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

void where(int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  const char *lit = "ab"; char lc = lit[0]; (void)lc;

  int* g = get();
  take(p);
  (void)g;
}

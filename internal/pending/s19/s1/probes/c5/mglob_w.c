#include <cerastes.h>
#include <stddef.h>
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}
static int counter;
int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(counter))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(counter))
{
  (void)"abc"[0];
  if (p == &counter) {
    keepr(p);
  }
  return 0;
}
int main(void)
{
  return 0;
}

#include <cerastes.h>
#include <stddef.h>
void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}
const char *same(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*r) && r == p)
{
  return p;
}
int f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  (void)"abc"[0];
  const char *q = "abc";
  const char *r = same(p);
  if (p == q) {
    keepr(r);
  }
  return 0;
}
int main(void)
{
  return 0;
}

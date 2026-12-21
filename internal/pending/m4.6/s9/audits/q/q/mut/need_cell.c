#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void f(const char *p, const char *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*q))
{
  char c = "abc"[0];
  (void)c;
  keepr(p);
}

int main(void)
{
  return 0;
}

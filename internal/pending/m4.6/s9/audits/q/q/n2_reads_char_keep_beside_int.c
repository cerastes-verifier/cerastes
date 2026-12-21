#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void f(const char *p, const int *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r))
    CERASTES_ENSURES(cerastes_reads(*r))
{
  char c = "abc"[0];
  (void)c;
  keepr(p);
}

int main(void)
{
  return 0;
}

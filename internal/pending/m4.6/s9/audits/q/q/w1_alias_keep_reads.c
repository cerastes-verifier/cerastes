#include <cerastes.h>
#include <stddef.h>

char g(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  char d = "abc"[2];
  (void)d;
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  char c = "abc"[1];
  (void)c;
  return g(p);
}

int h(void)
{
  const char *q = "abc";
  char v = f(q);
  (void)v;
  return 0;
}

int main(void)
{
  return 0;
}

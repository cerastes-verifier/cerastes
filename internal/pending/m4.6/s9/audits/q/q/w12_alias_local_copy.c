#include <cerastes.h>
#include <stddef.h>

char g(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char d = "abc"[2];
  (void)d;
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char c = "abc"[1];
  (void)c;
  const char *s = p;
  return g(s);
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  char v = f(q);
  CERASTES_CHECK(v == 97);
  return v - 97;
}

int main(void)
{
  return 0;
}

#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  char v = 0;
  if (p == q) {
    v = get(p);
    CERASTES_CHECK(v == 97);
  }
  return v;
}

int main(void)
{
  return 0;
}

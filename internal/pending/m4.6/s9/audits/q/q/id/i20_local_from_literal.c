#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static const char K[3] = {1, 2, 3};

char f(const char *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  const char *e = &K[i];
  const char *l = q + 1;
  return (char)(get(q) - get(e) + get(e) - get(l) + get(l));
}

int main(void)
{
  return 0;
}

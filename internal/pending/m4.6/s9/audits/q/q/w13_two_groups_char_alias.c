#include <cerastes.h>
#include <stddef.h>

static const char K[4] = {97, 98, 99, 0};

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(const char *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char a = K[i];
  char c = "xyz"[1];
  (void)a;
  (void)c;
  return get(p);
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  char v = f(q + 1, 2);
  CERASTES_CHECK(v == 98);
  return v - 98;
}

int main(void)
{
  return 0;
}

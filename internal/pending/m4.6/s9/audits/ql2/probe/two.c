#include <cerastes.h>
#include <stddef.h>

char get2(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == *a)
{
  return *a;
}

char f(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  const char *q = "abc";
  char x = 'x';
  char a = get2(q, q);
  char b = get2(p, &x);
  (void)a;
  return b;
}

int main(void)
{
  return 0;
}

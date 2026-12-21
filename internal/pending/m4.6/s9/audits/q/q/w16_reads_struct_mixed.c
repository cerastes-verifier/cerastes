#include <cerastes.h>
#include <stddef.h>

struct M {
  char c;
  int n;
};

int sum(const struct M *m)
    CERASTES_REQUIRES(cerastes_reads(*m))
    CERASTES_ENSURES(r, cerastes_reads(*m) && r == m->n)
{
  return m->n;
}

int f(const struct M *m)
    CERASTES_REQUIRES(cerastes_reads(*m))
    CERASTES_ENSURES(r, cerastes_reads(*m) && r == m->n)
{
  char c = "abc"[0];
  (void)c;
  return sum(m);
}

int main(void)
{
  return 0;
}

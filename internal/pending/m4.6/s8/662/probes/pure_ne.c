// probe: a pure function whose body compares two pointers
#include <cerastes.h>
#include <stdbool.h>

CERASTES_PURE bool eqp(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
{
  return a == b;
}

bool same(const char *a, const char *b)
    CERASTES_ENSURES(r, r == eqp(a, b));

int main(void)
{
  char x = 0;
  char y = 0;
  return same(&x, &y) ? 1 : 0;
}

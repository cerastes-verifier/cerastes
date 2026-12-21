#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(p == "abc")
{
  return get(p);
}

int main(void)
{
  return 0;
}

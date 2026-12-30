#include <cerastes.h>
#include <stddef.h>
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}
void get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
}
void keepr_range(const int *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_reads_range(p, n))
{
  (void)p;
}
void get_range(const int *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
}
const int *same(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*r) && r == p)
{
  return p;
}


const char *sames(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*r) && r == p)
{
  return p;
}
void gets(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p)){
  (void)p;
}
int main(int argc, char **argv)
{
  const char *q = sames(argv[0]);
  gets(q);
  return 0;
}

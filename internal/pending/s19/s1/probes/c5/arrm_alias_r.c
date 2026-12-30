#include <cerastes.h>
#include <stddef.h>
struct s { char a[2]; char c; };
void getm(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
}
int f(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  if (&p->c == q) {
    getm(p);
  }
  return 0;
}
int main(void)
{
  return 0;
}

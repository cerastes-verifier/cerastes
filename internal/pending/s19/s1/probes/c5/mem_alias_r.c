#include <cerastes.h>
#include <stddef.h>
struct s { char c; };
void getm(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->c))
    CERASTES_ENSURES(cerastes_reads(p->c))
{
  (void)p;
}
int f(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->c))
    CERASTES_ENSURES(r, cerastes_reads(p->c))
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

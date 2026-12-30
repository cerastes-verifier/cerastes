#include <cerastes.h>
#include <stddef.h>
static const int A[2] = {1, 2};
struct s { int c; };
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
  const int *q = A;
  if (&p->c == q) {
    getm(p);
  }
  return 0;
}
int main(void)
{
  return 0;
}

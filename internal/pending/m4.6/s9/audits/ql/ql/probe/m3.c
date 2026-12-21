#include <cerastes.h>
#include <stddef.h>

struct S { int a; char b; };
static const struct S KS = {1, 'x'};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  int c = KS.a;
  char d = "abc"[0];
  (void)c;
  (void)d;
  int v = get(p);
  return v;
}

int main(void)
{
  return 0;
}

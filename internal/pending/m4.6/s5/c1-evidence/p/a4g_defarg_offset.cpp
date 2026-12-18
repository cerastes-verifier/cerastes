#include <cerastes.h>
const char *g(const char *p = "abc" + 1)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p)
{
  return p;
}
const char *h(const char *p = "abc" + 1)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p)
{
  return p;
}
int f()
{
  const char *a = g();
  const char *b = h();
  CERASTES_CHECK(a == b);
  return 0;
}
int f2()
{
  const char *a = g();
  const char *b = g();
  CERASTES_CHECK(a != b);
  return 0;
}

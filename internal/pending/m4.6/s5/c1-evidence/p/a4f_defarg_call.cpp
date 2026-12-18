#include <cerastes.h>
const char *id(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}
const char *g(const char *p = id("abc"))
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}
int main()
{
  const char *a = g();
  const char *b = g();
  CERASTES_CHECK(a == b);
  return 0;
}

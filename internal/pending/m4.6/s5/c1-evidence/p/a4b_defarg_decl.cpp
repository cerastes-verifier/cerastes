#include <cerastes.h>
const char *g(const char *p = "abc")
    CERASTES_ENSURES(r, r == p);
int main()
{
  const char *a = g();
  const char *b = g();
  CERASTES_CHECK(a == b);
  return 0;
}

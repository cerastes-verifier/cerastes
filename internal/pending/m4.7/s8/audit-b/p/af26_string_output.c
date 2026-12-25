#include <cerastes.h>
#include <stddef.h>
#include <string.h>
const char* name(void) CERASTES_ENSURES(r, cerastes_string(r));
void keep(char* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  static char buf[4];
  keep(buf);
  buf[0] = 'a';
  buf[1] = 0;
  const char* q = name();
  size_t l1 = strlen(q);
  buf[0] = 0;
  size_t l2 = strlen(q);
  CERASTES_CHECK(l1 == l2);
}

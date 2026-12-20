#include <string.h>
#include <cerastes.h>
static char gbuf[8];
void clear_global(void)
    CERASTES_REQUIRES(cerastes_owns(gbuf))
    CERASTES_ENSURES(cerastes_owns(gbuf))
{
  memset(gbuf, 0, 8);
}
void clear_static_local(void)
{
  static char sbuf[8];
  memset(sbuf, 0, 8);
}

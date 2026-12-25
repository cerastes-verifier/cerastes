#include <cerastes.h>
extern int __foo;
int get(void)
    CERASTES_REQUIRES(cerastes_reads(__foo))
    CERASTES_ENSURES(cerastes_reads(__foo))
{
  return __foo;
}

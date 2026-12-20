#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef __EDG__
  return 0;
#else
  return 1;
#endif
}

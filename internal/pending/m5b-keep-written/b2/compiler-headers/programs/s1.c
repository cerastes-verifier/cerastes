#include <cerastes.h>
#include <stdlib.h>
int main(void) CERASTES_ENSURES(r, r == 2)
{
#ifdef _SIZE_T_DEFINED
  return 1;
#else
  return 2;
#endif
}

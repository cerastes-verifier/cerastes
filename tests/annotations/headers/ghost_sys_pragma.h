#pragma GCC system_header
#include <cerastes.h>
static inline int ghost_in_system_header(int x)
{
  CERASTES_GHOST(int sl = x);
  CERASTES_GHOST(sl = sl + 1);
  return x;
}

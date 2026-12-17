// A subscript of a register array: EDG's #138 is a warning in C that a system file drops, an error that the driver makes in a program file.
#include <cerastes.h>

static inline int sysroute_register_array(void)
{
  register int r[2] = {1, 2};
  return r[1];
}

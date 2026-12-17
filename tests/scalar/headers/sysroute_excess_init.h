// An excess initializer: EDG's #1162 is a warning in C that a system file drops, an error that the driver makes in a program file.
#include <cerastes.h>

static inline int sysroute_excess_init(void)
{
  int a[3] = {1, 2, 3, 4};
  return a[0];
}

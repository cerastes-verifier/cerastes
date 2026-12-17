// A multi-character constant: EDG's #1422 is a warning that a system file drops, an error that the driver makes in a program file (both modes).
#include <cerastes.h>

static inline int sysroute_multichar(void)
{
  int m = 'ab';
  return m;
}

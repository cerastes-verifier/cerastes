// A string literal longer than its array: EDG's #1828 is a warning in C that a system file drops, an error that the driver makes in a program file.
#include <cerastes.h>

static inline int sysroute_string_too_long(void)
{
  char t[2] = "abc";
  return t[0];
}

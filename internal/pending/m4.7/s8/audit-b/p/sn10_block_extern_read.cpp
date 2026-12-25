#include <cerastes.h>
int get(void)
{
  extern int __foo;
  return __foo;
}

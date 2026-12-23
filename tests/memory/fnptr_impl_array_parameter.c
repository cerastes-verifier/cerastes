// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4: signatures are compared after C's adjustment of parameter types (`int a[3]` is `int *`)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int ignore3(int [3])
{
  return 0;
}

int use(void)
{
  int (*p)(int *) = ignore3;
  return p(NULL);
}

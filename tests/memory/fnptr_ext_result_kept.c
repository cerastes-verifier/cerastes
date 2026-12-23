// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715): the result is kept in a local, tested and called
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

int use(int x)
{
  unop p = get();
  if (p != NULL)
  {
    return p(x);
  }
  return 0;
}

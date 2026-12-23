// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715): the result of a function without a body, not null by its contract, is called at once
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(r, r != NULL);

int use(int x)
{
  return get()(x);
}

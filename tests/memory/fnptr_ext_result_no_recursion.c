// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715), item 7: a function without a body that only returns a pointer, called beside a conversion; no cycle
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

void set(unop f)
    CERASTES_ENSURES(true);

static int cb(int x)
{
  return x;
}

int use(void)
{
  set(cb);
  return get() != NULL;
}

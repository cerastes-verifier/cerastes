// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715): the trusted contract compares the pointer with null: a function and a tested parameter meet it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void set_hook(int (*cb)(int))
    CERASTES_REQUIRES(cb != NULL);

void use(int (*p)(int))
{
  set_hook(inc);
  if (p != NULL)
  {
    set_hook(p);
  }
}

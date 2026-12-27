// expect: error postcondition @ L16
// expect: error postcondition @ L22
// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/const_arr_bool.c
// Pins: a wrong value of a middle listed element, the last listed one and a zero-filled one of a `bool` array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const bool F[5] = {true, false, true};

int middle(void)
    CERASTES_ENSURES(r, r == 1)
{
  return F[1] ? 1 : 0;  // <- here
}

int last(void)
    CERASTES_ENSURES(r, r == 0)
{
  return F[2] ? 1 : 0;  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 1)
{
  return F[4] ? 1 : 0;  // <- here
}

int main(void)
{
  return 0;
}

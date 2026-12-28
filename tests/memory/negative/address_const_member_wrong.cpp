// expect: error postcondition @ L15
// twin: tests/memory/address_const_member.cpp
// Pins: question 2020: the member holds the written address
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
static int g;

static const S K = {&g, 1};

int reads(void)
    CERASTES_ENSURES(r, r == 2)
{
  return K.p == &g ? 1 : 2;  // <- here
}

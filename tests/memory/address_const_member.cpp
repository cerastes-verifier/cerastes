// expect: verified
// expect: native-ok
// Pins: question 2020: a member of a `static const` structure that is written `&v` is read as that address. Twin: negative/address_const_member_wrong.cpp
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
static int g;

static const S K = {&g, 1};

int reads(void)
    CERASTES_ENSURES(r, r == 1)
{
  return K.p == &g ? 1 : 2;
}

int main(void)
{
  CERASTES_CHECK(K.p == &g);
  return K.p != &g;
}

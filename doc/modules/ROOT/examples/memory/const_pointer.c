// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const pointer to a const object of static storage names that object: its members are read through it, in the code and in the contract.
// Derived from tests/memory/const_ptr_init_const.c.
// tag::source[]
#include <cerastes.h>

struct limits {
  int min;
  int max;
};

static const struct limits standard = {0, 100};
static const struct limits *const active = &standard;

int clamp(int x)
    CERASTES_ENSURES(r, active->min <= r && r <= active->max)
{
  if (x < active->min) {
    return active->min;
  }
  if (x > active->max) {
    return active->max;
  }
  return x;
}

int main(void)
{
  int high = clamp(150);
  int low = clamp(-3);
  CERASTES_CHECK(high <= 100 && low >= 0);
  return high + low - 100;
}
// end::source[]

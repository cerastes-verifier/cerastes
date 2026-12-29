// expect: error postcondition @ L14
// twin: tests/scalar/static_assert_system_enumerator.cpp
// Pins: record 0024 item 3: beside the skipped assertions the function is verified as written
#include <atomic>
#include <cerastes.h>

static_assert((int)std::memory_order::seq_cst == 5);

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x)
{
  static_assert((int)std::memory_order::relaxed == 0);
  return x + 1;  // <- here
}

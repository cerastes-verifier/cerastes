// expect: verified
// expect: native-ok
// Pins: record 0024 item 3, question 2033's follow-up (half B session b2, part 3 (b)): a `static_assert` over an enumerator of a C++ library header, at file scope and in a function, is skipped again. The twin:
// negative/static_assert_system_enumerator_wrong.cpp
#include <atomic>
#include <cerastes.h>

static_assert((int)std::memory_order::seq_cst == 5);

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert((int)std::memory_order::relaxed == 0);
  return x + 1;
}

// expect: rejected cerastes-unsupported_expression @ L9
// expect: rejected cerastes-unsupported_expression @ L15
// twin: tests/scalar/pure_static_assert_body.c
// Pins: fail closed; record 0024 item 3 says it is skipped: half B's session b2. A `static_assert` over an enumerator of a system header, at file scope and in a
// function, is refused although right (question 2033's fix). The contract is right, so only the refusal fails the test
#include <atomic>
#include <cerastes.h>

static_assert((int)std::memory_order::seq_cst == 5);  // <- here

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert((int)std::memory_order::relaxed == 0);  // <- here
  return x + 1;
}

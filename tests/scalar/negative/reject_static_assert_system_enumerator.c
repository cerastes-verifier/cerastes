// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L16
// c-only: `_Static_assert` is C; the `.cpp` file has the C++ form
// twin: tests/scalar/pure_static_assert_body.c
// Pins: fail closed; record 0024 item 3 says it is skipped: half B's session b2. A `_Static_assert` over an enumerator of a system header, at file scope and in a
// function, is refused although right (question 2033's fix). The contract is right, so only the refusal fails the test
#include <pthread.h>
#include <cerastes.h>

_Static_assert(PTHREAD_CREATE_JOINABLE == 0, "x");  // <- here

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  _Static_assert(PTHREAD_CREATE_DETACHED == 1, "x");  // <- here
  return x + 1;
}

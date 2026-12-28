// expect: verified
// expect: native-ok
// c-only: `_Static_assert` is C; the `.cpp` file has the C++ form
// Pins: record 0024 item 3, question 2033's follow-up (half B session b2, part 3 (b)): a `_Static_assert` over an enumerator of a system header, at file scope and in a function, is skipped again, as the front end
// has checked it. The twin: negative/static_assert_system_enumerator_wrong.c
#include <pthread.h>
#include <cerastes.h>

_Static_assert(PTHREAD_CREATE_JOINABLE == 0, "x");

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  _Static_assert(PTHREAD_CREATE_DETACHED == 1, "x");
  return x + 1;
}

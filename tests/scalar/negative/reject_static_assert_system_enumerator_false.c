// expect: rejected static_assert @ L8
// c-only: `_Static_assert` is C
// twin: tests/scalar/static_assert_system_enumerator.c
// Pins: record 0024 item 3: the front end still checks the skipped assertion, so a false one over a system enumerator is an error
#include <pthread.h>
#include <cerastes.h>

_Static_assert(PTHREAD_CREATE_JOINABLE == 1, "x");  // <- here

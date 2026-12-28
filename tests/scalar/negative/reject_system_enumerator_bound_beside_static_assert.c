// expect: rejected cerastes-unsupported_expression @ L11
// c-only: `_Static_assert` is C
// twin: tests/scalar/static_assert_system_enumerator.c
// Pins: half B session b2 part 3 (b), Audit E5 (S1): the enumerator of an accepted assertion does not become one that a bound may use: `char b[IPPROTO_TCP];` in the file of the accepted `_Static_assert` stays
// refused. The claim is the front end's own, so only the refusal fails the test
#include <netinet/in.h>
#include <cerastes.h>

_Static_assert(IPPROTO_TCP == 6, "x");

int f(void) CERASTES_ENSURES(r, r == 6) { [[maybe_unused]] char b[IPPROTO_TCP]; return sizeof(b); }  // <- here

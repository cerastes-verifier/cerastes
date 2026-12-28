// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/literal_lengths_prefixed.c
// Pins: record 0084 C3 (ii), the refusal that stays beside part 3 (a): a prefixed literal joined with a system macro's string stays refused in an array's size, its length being the platform's. The claim is the
// front end's own, so only the refusal fails the test
#include <cstddef>
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)

void of_a_system_macro() { [[maybe_unused]] char b[sizeof(L"a" XS(NULL))]; CERASTES_CHECK(sizeof b == 32); }  // <- here

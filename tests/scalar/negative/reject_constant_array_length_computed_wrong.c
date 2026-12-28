// expect: rejected cerastes-unsupported_expression @ L9
// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C3 (the array-type sentence, question 2011): an array type whose length the front end computed and that no written bound gives is refused where it is named by `__typeof__`, with nothing else in the file for the gate to report behind
#include <cerastes.h>

void a2(void) { [[maybe_unused]] int n = (int)sizeof(__typeof__(__func__)); CERASTES_CHECK(n == 3); }  // <- here
unsigned long of_pretty(void) { return sizeof(__typeof__(__PRETTY_FUNCTION__)); }  // <- here
void of_function(void) { [[maybe_unused]] char a[sizeof(__typeof__(__FUNCTION__))] = {0}; a[1] = 1; }  // <- here

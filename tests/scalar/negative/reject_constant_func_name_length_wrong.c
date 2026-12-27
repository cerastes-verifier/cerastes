// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_type @ L15
// mode: c23, c++20
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C3 (the array-type sentence): the same where the compilers agree (`__func__`): refused all the same, a count without a written bound (today's gates over such types report; the form that only the last gate sees stands in reject_constant_array_length_computed_wrong.c)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

void a1(void) { [[maybe_unused]] int n = (int)sizeof(__func__); CERASTES_CHECK(n == 3); }  // <- here
void a3(void) { typedef __typeof__(__func__) N; [[maybe_unused]] int n = (int)sizeof(N); CERASTES_CHECK(n == 3); }  // <- here
void a4(void) { [[maybe_unused]] char a[sizeof __func__] = {0}; [[maybe_unused]] int n = (int)sizeof a; CERASTES_CHECK(n == 3); }  // <- here
void a5(void) { [[maybe_unused]] int n = (int)sizeof(__FUNCTION__); CERASTES_CHECK(n == 3); }  // <- here

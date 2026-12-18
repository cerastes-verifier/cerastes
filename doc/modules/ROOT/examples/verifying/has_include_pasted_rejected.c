// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// A macro that pastes `__has_` onto `include` forms the file query `__has_include`: the branch would depend on whether a file exists on the machine that verifies, so it is rejected at the line that evaluates it.
// Derived from tests/memory/negative/lit_reject_has_include_pasted.c.
// tag::source[]
#include <cerastes.h>

#define HAS(x) __has_##x

#if HAS(include)("config.h")
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
// end::source[]

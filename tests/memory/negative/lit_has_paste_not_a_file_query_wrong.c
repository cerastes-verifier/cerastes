// expect: rejected cerastes-config_macro_read @ L9
// expect: rejected cerastes-config_macro_read @ L15
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: the same unit with the result claimed to be 0 (the pasted attribute test and the unused pasting macro are accepted, so the error is the claim's, at the return), both modes Re-expected in M4.6 session 10 (question 673, the owner's answer (a)): `__has_c_attribute`/`__has_cpp_attribute` are capability probes the front end answers for itself (decision 0011 item 4, configuration macros, group E), so the pasted attribute test is a configuration read. Two errors, the lines the c1 build reported for the unshifted file (orchestrator, question 673's build): the formed name (route (b), at the earliest own piece, `__has_` in `#define H(x) __has_##x`) and the expansion record rooted at `HAS_ATTR` (the `#if` line); the second `expect:` line moved the file down by one line, so they are L9 and L15 here. The twin: line moved from the positive test (now a rejected test, which the harness refuses as a twin target) to tests/scalar/config_own_macro_ifdef.c.
// Expectation written with the change of record 0075 item 10 (l), question 647, before this test's first run: postcondition at the marked line
#include <cerastes.h>
#define CAT(a, b) a##b
#define H(x) __has_##x
#ifdef __cplusplus
#define HAS_ATTR(x) CAT(__has_, cpp_attribute)(x)
#else
#define HAS_ATTR(x) CAT(__has_, c_attribute)(x)
#endif
#if HAS_ATTR(nodiscard)
#define SEEN 1
#else
#define SEEN 0
#endif
int seen(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;  // <- here
}

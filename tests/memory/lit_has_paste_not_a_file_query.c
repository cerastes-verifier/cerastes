// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0075 item 10 (l), question 647: a macro that pastes `__has_` onto a word is refused only when what it forms is evaluated as a file query (`__has_include`, `__has_include_next`, `__has_embed`): here it forms the attribute test (`__has_c_attribute` in C, `__has_cpp_attribute` in C++), which is no fact of the verifying machine's files, and a second pasting macro is defined and never invoked (no evaluation, no record): verified in both modes. The neighbour of the lit_reject_has_*_pasted* pins
// Expectation from the side session's probe r7.cpp (verified on side-has-include's build), written before this test's first run: verifies in both modes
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
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

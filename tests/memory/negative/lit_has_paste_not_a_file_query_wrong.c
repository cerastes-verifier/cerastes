// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: the same unit with the result claimed to be 0 (the pasted attribute test and the unused pasting macro are accepted, so the error is the claim's, at the return), both modes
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

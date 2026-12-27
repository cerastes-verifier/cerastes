// expect: rejected cerastes-preprocessor_state_change @ L14
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: M5b's Audit P+A item 1 (probes/audit-pa/rev1.c): a macro between a function-like macro's name and its `(` stops the invocation in cerastes's reading (no `_Pragma` event at all) and not in another compiler's, where `pack(1)` runs. What refuses it is the scan of the own file's `_Pragma` (the line of the `#define`), and behind it the comparison of the two readings; here the scan is first, so the comparison is not reached
// Pre-registered from record 0074 item 18 before the code. The `static_assert` states what a wrong acceptance would prove: `sizeof(struct S) == 8`, while clang's binary has 5
#include <cerastes.h>

#ifdef CERASTES_ATTRIBUTES_
#define ANN [[maybe_unused]]
#else
#define ANN
#endif
#define ID(x) x
#define F(p) _Pragma("pack(1)") F(p)

ID(void F ANN (int x);)

struct S
{
  char c;
  int i;
};
static_assert(sizeof(struct S) == 8, "size");

int g(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

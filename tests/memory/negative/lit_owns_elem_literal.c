// expect: error permission @ L17
// mode: c23
// c-only: a string literal (const char[] in C++) is not convertible to `char *` there: the program is ill-formed in C++20 (a C-only shape, record 0075 item 10)
// twin: tests/memory/lit_reads_elem_subscript.c
// Pins: `cerastes_owns(s[1])` is the range of one cell (record 0065 item 9), so a literal argument is not refused as a single-cell atom, but a literal is never owned: the call needs to own a cell it holds only a read share of: permission at the call
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: permission at the call (a literal is never owned; UNCERTAIN: whether the diagnostic is permission or the refusal of the single-cell atom, the briefing says permission)
#include <cerastes.h>
#include <stddef.h>
void own(char *s)
    CERASTES_REQUIRES(cerastes_owns(s[1]))
    CERASTES_ENSURES(cerastes_owns(s[1]))
{
}

void h(void)
{
  own("abc");  // <- here
}

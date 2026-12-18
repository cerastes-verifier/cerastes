// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23
// c-only: a string literal (const char[] in C++) is not convertible to `char *` there: the program is ill-formed in C++20 (a C-only shape, record 0075 item 10)
// twin: tests/memory/lit_reads_star_param_pointer_local.c
// Pins: a literal written as the argument of a parameter whose atom is the single cell `cerastes_owns(*s)`: refused (M8) at the argument with the single-cell-atom text, as the reads side is (lit_reject_single_cell_atom_param.c); a literal is never owned
// Pre-registered from record 0075 item 10 ((k), session 6 pins of the re-read FIX5's issue 2, question 640), before any run: rejected cerastes-unsupported_expression at the call (the argument), as the reads side (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
void own(char *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
}

void h(void)
{
  own("abc");  // <- here
}

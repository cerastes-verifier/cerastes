// expect: frontend-error exp_primary_expr @ L10
// mode: c23, c++20
// twin: tests/annotations/seq_of.c
// Pins: 0074 item 2 (`cerastes_seq_of(T, e_1, ..., e_n)`, n at least 1): `cerastes_seq_of(int)` with no element leaves `cerastes_seq_new_(1, )` after the macro's expansion: the front end's own "expected an expression" at the line of the use, in both modes (measured with the draft header `cand_b.h` on 2026-12-10); the reader never sees it
// Pre-registered from record 0074 (Part A), before any run: one front-end error at the line of the use; if the shipped header's macro differs (an arity check of its own), the diagnostic is a question-160 candidate
#include <cerastes.h>

CERASTES_PURE cerastes_seq(int) none_of(void)
{
  return cerastes_seq_of(int);
}

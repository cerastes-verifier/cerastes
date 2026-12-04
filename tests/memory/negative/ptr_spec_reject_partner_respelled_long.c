// expect: rejected cerastes-unsupported_annotation @ L13
// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L37
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 items 1 and 9 (audit round C-b, finding F4: MATCHED on the audited build, against the record; a fix is being built): the pair a `requires` element atom and an `ensures` range of ONE element written with a `long` count (`owns(p[i])` against `owns_range(&p[i], 1L)`, `owns(p[0])` against `owns_range(p, 1L)`) is the same refusal as with the count `1`, "names the same range of one element spelled differently" (ptr_spec_reject_partner_offsets.c's `elem_vs_range`), not a partner: write the pair with one spelling. Both orders (Task 9, the reverse of finding F4; the encoder's probe q16 refused the order with the count `1`, edg-backend report 12): a `requires` range of one element against an `ensures` element atom, `owns_range(p, 1L)` against `owns(p[0])` and `owns_range(&p[i], 1)` against `owns(p[i])`, is the same refusal, at the `ensures` clause
// Pre-registered from record 0065 item 9 (question 511) and the auditor's r38, r39 and r40 of round C-b (r38 with `1` is refused with the text; r39 and r40 with `1L` verify on the audited build: `respelled` is computed in encode.cpp's finish_atoms and the partner is set anyway when the counts are the same expression), before any run: rejected at each ensures. UNSURE: the tag (the same as ptr_spec_reject_partner_offsets.c's rows: `cerastes-unsupported_annotation`) and the line of the `ensures` clause (it is the clause that the refusal names there); the reverse rows (L29, L37) are pre-registered from probe q16's text and line (the `ensures` clause; `cerastes-unsupported_annotation`: "an `ensures` `owns(p[i])` against a `requires` atom that names the same range of one element spelled differently") with the counts `1L` (rev_0, not probed) and `1` (rev_i, the probed order); rows moved by two lines for the two new expect lines (the file is new this session)
#include <cerastes.h>

int respell_i(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns_range(&p[i], 1L))  // <- here
{
  (void)p;
  return i;
}

int respell_0(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns_range(p, 1L))  // <- here
{
  (void)p;
  return 0;
}

int rev_0(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1L))
    CERASTES_ENSURES(cerastes_owns(p[0]))  // <- here
{
  (void)p;
  return 0;
}

int rev_i(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns_range(&p[i], 1) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]))  // <- here
{
  (void)p;
  return i;
}

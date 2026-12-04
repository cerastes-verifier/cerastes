// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L51
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: 0065 item 7's paragraph "The new forms inside an index or a count" (question 515, settled with the advisor; M8): in a CONTRACT a pointer difference is refused where it would be a count (`owns_range(p, q - p)`), a base offset (`owns_range(p + (q - p), n)`), an index (`p[q - p]` in a requires) and a quantifier's trailing argument (`cerastes_forall(nonneg, p, q - p)`); the refusal has a `check.cpp` backstop built in Part C's first sub-step. One rejected form per function. The last function, `check_index_diff`, is the case pair of the earlier draft turned into a pin by the audit and the end-to-end probe (question 515 settled as REFUSED: in a `check` and in a loop invariant a difference as an index stays refused, `check(a[q - p] == 0)`, M8): the encoder's rule for an index in an annotation refuses it with the text 'in an atom's count, an atom's offset, an element's index (in a `check` and in a loop invariant too ...)' ||| CORRECTED after the second end-to-end probe (edg-backend report 8; question 160): L17 and L25 print `unsupported_expression` (the encoder's one text for a difference in a count, an offset, an index or a trailing argument), not `unsupported_annotation`; L40's program was wrong (`q - p` is `long` and `nonneg`'s parameter was `int`: forall_argument_mismatch), `nonneg` now takes a `long`, so the refusal is the difference's. ||| Pre-registered from record 0065 item 7's paragraph (question 515), before any run, and NOT PROBED on the frozen build (R2 ran the two other pin files only): Rows L17 to L40: the audit ran the staged copies and listed this file as failing nowhere, so they are likely right, but tag and stage were never probed on the frozen build (UNSURE); L51 rests on edg-backend report 3's probes s08 and s09. Guessed from the frozen binaries' tags for the old refusal (a count and an offset of an atom: unsupported_annotation; a value in an index or an argument: unsupported_expression). If the first run on the joined build shows another tag or stage, correct the row under question 160 with the advisor
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, long n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int count_diff(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, q - p) && cerastes_live(q))  // <- here
{
  (void)p;
  (void)q;
  return 0;
}

int offset_diff(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (q - p), n) && cerastes_live(q))  // <- here
{
  (void)p;
  (void)q;
  return n;
}

int index_diff(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_live(q) && 0 <= p[q - p])  // <- here
{
  (void)q;
  return n;
}

int quantifier_diff(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_live(q) && cerastes_forall(nonneg, p, q - p))  // <- here
{
  (void)q;
  return n;
}

int check_index_diff(void)
{
  int a[4] = {0, 0, 0, 0};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK(a[q - p] == 0);  // <- here
  *p = 0;
  *q = 0;
  return a[0];
}

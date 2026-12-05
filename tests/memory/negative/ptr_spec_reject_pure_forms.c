// expect: rejected cerastes-unsupported_annotation @ L15
// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L47
// expect: rejected cerastes-unsupported_expression @ L52
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 items 1, 7 and 8 (home M8: the owner, question 451, and question 493): a `pure` function's own requires and ensures stay closed to a range or element atom at an offset (the first two rows: session 2's ptr_spec_reject_range_pure_own_contract.c, probe-confirmed by edg-backend report 5, probes r22 and e24), to the value form `p + 1`, to a pointer difference and to an ordering (the next three rows, new in session 3, written with only the atoms a pure requires accepts: `live` there is a refusal of its own, reject_pure_live_in_requires.c, so it is not used), and the same forms in a pure function's BODY (the last two rows: a sum at `p + 1` and a pointer difference; one Viper function serves code and annotations, so an ordering comparison would mean two things). There is no session-1 pin for pure bodies or for these contract forms: R1 of the first five rows is a probe of the frozen build, not a pin
// R2 (test-mutator-2, Task 3 item 1: one run of a copy of this file on the frozen build of aeffe16c, both modes): L15 and L21 unsupported_annotation, L27, L33, L39 and L47 unsupported_expression are what the frozen binaries print today. L52 (a pure function's body `q - p`) was NOT refused today: body_diff had no contract and is never called, so, probably, the frozen build made no Viper function of it (record 0062: a pure function that is called or carries a contract; not confirmed); body_diff now carries a requires (the same shape as body_add), which the frozen build has NOT run, so L52's row is UNSURE (record item 1 rejects a pointer difference in a pure body; if the first run on the joined build prints nothing at L52, the refusal is missing: report it, do not weaken the row)
#include <cerastes.h>

CERASTES_PURE int range_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p + 1, n))  // <- here
{
  return p[1];
}

CERASTES_PURE int elem_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads(p[1]))  // <- here
{
  return p[1];
}

CERASTES_PURE int value_pure(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && p + 1 == q)  // <- here
{
  return 0;
}

CERASTES_PURE int diff_pure(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && q - p == 1)  // <- here
{
  return 0;
}

CERASTES_PURE bool order_pure(const int *p, const int *q)
    CERASTES_ENSURES(r, r == (p < q))  // <- here
{
  return true;
}

CERASTES_PURE int body_add(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p, n))
{
  return *(p + 1);  // <- here
}

CERASTES_PURE long body_diff(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3))
{
  return q - p;  // <- here
}

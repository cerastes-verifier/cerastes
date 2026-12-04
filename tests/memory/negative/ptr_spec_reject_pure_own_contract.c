// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_base_offsets.c
// Pins: 0065 items 1 and 10 (M4.5f1: the owner, question 451, and question 493): a `pure` function's OWN `requires` and `ensures` stay closed to `p + c` and `&p[c]` as the pointer argument of an application, although an ORDINARY function's contract takes them (item 10: the twin's `tail_sum`, whose `ensures` applies `sum_to(&a[1], n - 1)`): the contract of a `pure` function is the precondition and postcondition of one Viper function that code and annotations share
// Pre-registered from the brief of Task 5 (item 6: add one pin row for the pure function's own contract if no file has it), before any run on the joined build. UNSURE: the tag (the checker's application rule prints `unsupported_expression` for a non-formal argument of an application in a contract today; the joined build may refuse it first with the M4.5f1 text of `reject_pure_forms.c`'s rows) and the line (the argument is on the `ensures` line)
#include <cerastes.h>

CERASTES_PURE int first_of(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

CERASTES_PURE int second_of(const int *a, int n)
    CERASTES_REQUIRES(1 < n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, r == first_of(a + 1, n - 1))  // <- here
{
  return a[1];
}

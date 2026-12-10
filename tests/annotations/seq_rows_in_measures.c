// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3 and 5: the rows of `_at`, `_take` and `_drop` inside a measure (a `pure` function's, an ordinary function's, a loop's) are proved from the contract when it states the bounds; the twins fail each its own row (negative/seq_measure_*_fail.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a3_measure.c, a3_measure_fn.c, a3_loop.c), before any run: verifies in both modes ; corrected after its first run (question 160, test-mutator report 12): a `pure` function's body is exactly one `return E;` (decision 0062), so the unused `s` is read in the returned expression instead of by a `(void)s;` statement (the first run said `pure_function` at each); the `?:` has equal arms, the `_at` row of m_at is guarded by its `requires`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int m_drop(cerastes_seq(int) s)
    CERASTES_REQUIRES(5 <= cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(cerastes_seq_drop(s, 5)))
{
  return cerastes_seq_len(s) == 0 ? 1 : 1;
}

CERASTES_PURE int m_take(cerastes_seq(int) s)
    CERASTES_REQUIRES(5 <= cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(cerastes_seq_take(s, 5)))
{
  return cerastes_seq_len(s) == 0 ? 1 : 1;
}

CERASTES_PURE int m_at(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_at(s, 0))
{
  return cerastes_seq_at(s, 0) == 0 ? 1 : 1;
}

int fm_drop(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_DECREASES(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1), 1)))
{
  return n;
}

int fm_at(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_DECREASES(cerastes_seq_at(cerastes_seq_of(int, 1), 0))
{
  return n;
}

int loop_measure_drop(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i, cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1, 2), 2)))
  while (i < 3) {
    i = i + 1;
  }
  return i;
}

int loop_measure_at(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i + cerastes_seq_at(cerastes_seq_of(int, 1, 2), 1))
  while (i < 3) {
    i = i + 1;
  }
  return i;
}

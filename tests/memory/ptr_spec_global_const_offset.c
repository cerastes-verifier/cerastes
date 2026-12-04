// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7's paragraph on a global array plus a constant (question 510, settled with the advisor on the encoder's probes of session 3: built, as code builds it; the folded and the written spelling get one verdict): in a `check` and a loop invariant of `main`, a pointer local `q = g + 1` compared with `g + 1` alone, as a LATER conjunct (`0 <= i && q == g + 1`: the spelling C23's front end folds to an address constant), and in a loop invariant; the quantifier `cerastes_forall(nonneg, g + 1, 3)` and the applications `sum_to(g + 1, 3)` and `sum_to(&g[1], 3)` (the read class's interval moves with the offset: the sum is g[1] + g[2] + g[3] = 9, not -1 + 2 + 3 = 4; g[0] is negative so `forall(nonneg, g + 1, 3)` is true only over the offset base, and a lowering that drops the constant fails the positive); the file replaces session 3's held pin ptr_spec_reject_forall_global_const_offset.c (that pin is in the reserve). The global is `static`, in `main`, as tests/memory/global_array_forall_pure.c has it (a global array named in a check)
// Pre-registered from record 0065 item 7's paragraph (question 510), before any run: verifies. UNSURE: C23's folded spelling as a later operand and as a pure application's argument (the paragraph says the encoder reads the address constant's original expression for the offset form; the probes of session 3 were run on the gate-open build); the loop invariant's `q == g + 1` with q a pointer local never reassigned; every function of the file is unprobed in this exact shape, so one failure fails the whole positive (split it on the orchestrator's word). Corrected after the fifth end-to-end probe (question 160, a program fault, no row changed): the one-step check `sum_to(g + 1, 3) == 9` is unprovable whatever the base (the recursive definition unfolds one step per check, record 0062: `sum_to(g, 4) == 8` fails with no offset, as does a local array's), so each application is written as a staircase (`sum_to(X, 1) == 2`, `sum_to(X, 2) == 5`, `sum_to(X, 3) == 9`) which the probe verified for `g + 1` and `&g[1]` one at a time; UNSURE: both staircases in one function
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

static int g[4] = {-1, 2, 3, 4};

int main(void)
{
  int *q = g + 1;
  int i = 1;
  CERASTES_CHECK(q == g + 1);
  CERASTES_CHECK(0 <= i && q == g + 1);
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == g + 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  CERASTES_CHECK(cerastes_forall(nonneg, g + 1, 3));
  CERASTES_CHECK(sum_to(g + 1, 1) == 2);
  CERASTES_CHECK(sum_to(g + 1, 2) == 5);
  CERASTES_CHECK(sum_to(g + 1, 3) == 9);
  CERASTES_CHECK(sum_to(&g[1], 1) == 2);
  CERASTES_CHECK(sum_to(&g[1], 2) == 5);
  CERASTES_CHECK(sum_to(&g[1], 3) == 9);
  *q = 2;
  return g[0] + 1;
}

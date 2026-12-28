// expect: error precondition @ L30
// expect: error uninitialized @ L49
// mode: c23, c++20
// twin: tests/memory/pure_member_quantified.c
// Pins: 0082 item 11 (F2), the carrier of a loop's obligation lines of a callee's quantified clause at a member array (the lint does not ask that they are there): `lowest_in_loop` applies `firstnn` to s.val, which holds -1 past the first element, in a loop invariant; `unwritten_in_loop` applies `last` to a member array that is never written, in a loop invariant, whose flag rows are obligation lines too
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int lowest_in_loop(void)
{
  struct table s = {4, {1, -1, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && firstnn(s.val, 4) >= 0) // <- loop
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s.len;
}

CERASTES_PURE int last(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[n - 1];
}

int unwritten_in_loop(void)
{
  struct table s;
  s.len = 4;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && last(s.val, 4) * 0 == 0) // <- unw
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s.len;
}

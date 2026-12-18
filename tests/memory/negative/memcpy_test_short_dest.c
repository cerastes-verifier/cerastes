// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/verifast/memcpy.c
// Pins: memcpy.c, an off-by-one bound in the caller: the destination array has six bytes and the call copies seven, so `cerastes_owns_range(dest, 7)` is not held; the one error is at the call, `permission` (the call needs to own `buffer2[0..7)`)
// Pre-registered from the port's own claims (record 0075 Part P), before any run: out-of-bounds at the marked line. First-run correction (question 160): the category is `permission`, "calls `vf_memcpy`, which needs to own `buffer2[0..7)`, without owning it" (the array is shorter than the callee's range atom), not `out-of-bounds`; the line is the one pre-registered
#include <cerastes.h>

CERASTES_PURE bool vf_same(int k, const char *a, const char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void vf_memcpy(char *dest CERASTES_MUST_INIT, const char *src, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count))
    CERASTES_ENSURES(cerastes_owns_range(dest, count) && cerastes_reads_range(src, count) && cerastes_forall(vf_same, dest, src, count))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, dest, src, i))
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    dest[i] = src[i];
  }
}

void vf_memcpy1(char *dest CERASTES_MUST_INIT, const char *src, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count))
    CERASTES_ENSURES(cerastes_owns_range(dest, count) && cerastes_reads_range(src, count) && cerastes_forall(vf_same, dest, src, count))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, dest, src, i))
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    dest[i] = src[i];
  }
}

void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[6];
  vf_memcpy(buffer2, buffer1, 7);  // <- here
  CERASTES_CHECK(buffer2[5] == '!');
}

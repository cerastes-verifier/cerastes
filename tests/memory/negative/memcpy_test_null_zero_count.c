// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/verifast/memcpy.c
// Pins: memcpy.c (Audit P B1), a precondition stronger than the original's: VeriFast's `memcpy(0, 0, 0)` verifies (`chars_(p, 0, _)` says nothing of `p`), but the range atoms need a non-null pointer into a live block even for an empty range, so the call with two null pointers and a zero count is refused; the one error is `permission` at that call (stated in Adaptation (3) of memcpy.c and memcmp.c)
// Pre-registered from the port's own claims (record 0075 Part P), before any run: permission at the marked line (the auditor's probe of the same call: `permission`, "calls `vf_memcpy`, which needs to own the range the pointer points to, without owning it", 27.5 s)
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
  char buffer2[7];
  vf_memcpy((char *)0, (const char *)0, 0);  // <- here
  vf_memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '!');
}

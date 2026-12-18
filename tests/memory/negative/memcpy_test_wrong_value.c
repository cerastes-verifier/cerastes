// expect: error check @ L48
// mode: c23, c++20
// twin: tests/memory/verifast/memcpy.c
// Pins: memcpy.c, a wrong copied value in the caller: `test` claims `buffer2[5]` is `'?'`; the copy gives `'!'` through the contract's `cerastes_forall(vf_same, ..)`, so the one error is the `check`
// Pre-registered from the port's own claims (record 0075 Part P), before any run: check at the marked line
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
  vf_memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '?');  // <- here
}

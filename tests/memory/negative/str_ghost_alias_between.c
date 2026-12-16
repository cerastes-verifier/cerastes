// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/str_ghost_arg_write.c
// Pins: 0075 item 6 (Audit B, a write between the argument's evaluation and the call): len(buf, zap(buf)) writes the buffer in the second argument; the ghost is the first zero at the call, so the length is 0 and the claim n == 3 (the length before the write) fails
// Pre-registered from record 0075 item 6 (Part B), before any run: unsequenced at the call (an inferred category: if the call verifies, that is a finding)
// (len has a verified body in this file and its twin, so the twin builds natively)
// Pre-run correction (first run, question 160; finding reported to the orchestrator): the first form (two(buf, zap(buf)) with a callee that does not look at the length) VERIFIED, not unsequenced: C leaves the order of the argument evaluations unspecified but the pointer value buf is not a read of the cells, so nothing is unsequenced, and the verdict is sound either way (the ghost is taken at the call). The program and the expect are replaced: the callee returns strlen(a), and the check n == 3 would hold only if the ghost were computed before the write (probe: n == 0 verifies, in the twin)
#include <cerastes.h>
#include <stddef.h>

size_t zap(char *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 4) && p[0] == 0 && r == 7)
{
  p[0] = 0;
  return 7;
}

size_t len(const char *a, size_t k)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a) && r == cerastes_strlen(a))
{
  size_t i = 0;
  (void)k;
  CERASTES_INVARIANT(i <= cerastes_strlen(a))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0) {
    i++;
  }
  return i;
}

size_t probe(void)
{
  char buf[4] = "abc";
  size_t n = len(buf, zap(buf));
  CERASTES_CHECK(n == 3);  // <- here
  return n;
}

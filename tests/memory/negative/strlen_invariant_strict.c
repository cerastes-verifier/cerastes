// expect: error invariant-entry @ L16
// expect: error invariant-preserved @ L16
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c, an off-by-one invariant: `(size_t)i < cerastes_strlen(s)` is false at entry for the empty string and after the last increment (`i == cerastes_strlen(s)` when the terminator is read next); the cause is the one clause, reported as `invariant-entry` and `invariant-preserved` at it
// Pre-registered from the port's own claims (record 0075 Part P), before any run: invariant-entry and invariant-preserved at the marked line (UNSURE: whether Silicon reports both; the first run decides)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= INT_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i < cerastes_strlen(s))  // <- here
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {
    if (s[i] == 0) {
      break;
    }
  }
  return i;
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 4 (the orchestrator's decision in part-b-build.md): cerastes_strlen as an argument of a pure function's application in an ensures and in a check: ch_at(s, cerastes_strlen(s)) is the terminator, read under the atom's range (s, strlen(s) + 1)
// Pre-registered from record 0075 item 4 (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE char ch_at(const char *s, size_t k)
    CERASTES_REQUIRES(k <= 100 && cerastes_reads_range(s, k + 1))
{
  return s[k];
}

int term_by_pure(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 50)
    CERASTES_ENSURES(r, cerastes_string(s) && ch_at(s, cerastes_strlen(s)) == 0 && r == 0)
{
  CERASTES_CHECK(ch_at(s, cerastes_strlen(s)) == 0);
  (void)s;
  return 0;
}

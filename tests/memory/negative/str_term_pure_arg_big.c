// expect: error precondition @ L19
// mode: c23, c++20
// twin: tests/memory/str_term_pure_arg.c
// Pins: 0075 item 4 (the pure application's argument rows, owed.md rows `(sl + 1) <= 100`): ch_at(s, cerastes_strlen(s)) with a length up to 200: the pure function's requires k <= 100 fails at the check
// Pre-registered after the mutation run of Part B (owed.md families F2/F5), before any run on frozen/b2 (the category is read from the .vpr.map of frozen/b1: see the report)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE char ch_at(const char *s, size_t k)
    CERASTES_REQUIRES(k <= 100 && cerastes_reads_range(s, k + 1))
{
  return s[k];
}

int term_big(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 200)
    CERASTES_ENSURES(r, cerastes_string(s))
{
  CERASTES_CHECK(ch_at(s, cerastes_strlen(s)) == 0);  // <- here
  return 0;
}

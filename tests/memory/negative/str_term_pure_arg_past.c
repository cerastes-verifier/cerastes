// expect: error permission @ L21
// expect: error precondition @ L21
// mode: c23, c++20
// twin: tests/memory/str_term_pure_arg.c
// Pins: 0075 item 4 (an argument of a pure application): ch_at(s, cerastes_strlen(s) + 1) needs reads_range(s, strlen(s) + 2), one more than the atom holds (k stays within the pure function's own bound k <= 100)
// Pre-registered from record 0075 item 4 (Part B), before any run: permission at the marked line
// Pre-run correction (first run, question 160): one cause, two rows at the line: the call of ch_at reports the read permission (in the argument) and the precondition of ch_at (its reads), both for the count strlen + 2 past the atom range; the precondition expect is added
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE char ch_at(const char *s, size_t k)
    CERASTES_REQUIRES(k <= 100 && cerastes_reads_range(s, k + 1))
{
  return s[k];
}

int term_by_pure(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 50)
    CERASTES_ENSURES(r, cerastes_string(s))
{
  CERASTES_CHECK(ch_at(s, cerastes_strlen(s) + 1) == 0);  // <- here
  return 0;
}

// expect: error precondition @ L20
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (after the atom in a requires): a caller passes the count 4 for "abc" where the callee requires n <= cerastes_strlen(s)
// Pre-registered from record 0075 item 4 (Part B), before any run: precondition at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t at_most(const char *s, size_t n)
    CERASTES_REQUIRES(cerastes_string(s) && n <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  (void)s;
  return n;
}

size_t use_at_most(void)
{
  char buf[4] = "abc";
  return at_most(buf, 4);  // <- here
}

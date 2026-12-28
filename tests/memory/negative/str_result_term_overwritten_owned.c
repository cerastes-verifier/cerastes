// expect: error precondition @ L36
// mode: c23, c++20
// twin: tests/memory/str_result_write_through.c
// Pins: record 0078 item 12: a caller that owns its string overwrites the terminator between the call and the use (record 0075 item 6 (ii), row NEW-T)
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: precondition at the call (as `str_call_owned_term_overwritten.c`)
#include <cerastes.h>
#include <stddef.h>

const char *tail(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_strlen(r) == cerastes_strlen(s) - i)
{
  return s + i;
}

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

void owned(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
{
  const char *p = tail(s, 0);
  size_t len = my_strlen(s);
  (void)len;
  s[len] = 'x';
  size_t n = my_strlen(p);  // <- here
  (void)n;
}

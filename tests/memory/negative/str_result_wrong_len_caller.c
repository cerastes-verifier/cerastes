// expect: error check @ L37
// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: a caller claims the whole string's length for the tail of its parameter and of a literal
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: check at both marked lines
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

void of_param(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  const char *p = tail(s, 1);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == cerastes_strlen(s));  // <- here
}

void of_literal(void)
{
  const char *p = tail("abc", 1);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == 3);  // <- here
}

// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/str_result_write_through.c
// Pins: record 0078 item 12: a new zero stored between the call and the use shortens the string: the old length is claimed
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: check at the marked line: the length is 1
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

void of_array(void)
{
  char buf[4] = "abc";
  const char *p = tail(buf, 0);
  buf[1] = 0;
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == 3);  // <- here
}

// expect: error out-of-bounds @ L48
// mode: c23, c++20
// twin: tests/memory/str_result_locals.c
// Pins: record 0078 item 12 with record 0075 item 6 (iv): the tied result, not shown to be before the terminator, is stepped once and passed as a string
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: out-of-bounds at the call; UNSURE: forming `q` one past the terminator could fail first, at `q++`
#include <cerastes.h>
#include <stddef.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    if (s[i] == c) {
      return (char *)(s + i);
    }
    i++;
  }
  return NULL;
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

size_t skip(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  const char *p = find(s, 'a');
  if (p == NULL) {
    return 0;
  }
  const char *q = p;
  q++;
  return my_strlen(q);  // <- here
}

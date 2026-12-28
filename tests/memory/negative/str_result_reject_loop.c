// expect: rejected cerastes-string @ L50
// mode: c23, c++20
// twin: tests/memory/str_result_loop.c
// Pins: record 0078 item 12: `p = find(p + 1, c)` in a loop: the local is assigned, so it is not tied, and it is refused at the call with its reason
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the call in the loop; UNSURE: the line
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

size_t count(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  size_t n = 0;
  size_t fuel = 4;
  const char *p = find(s, 'a');
  CERASTES_INVARIANT(fuel <= 4 && n <= 1)
  CERASTES_DECREASES(fuel)
  while (fuel > 0 && p != NULL && *p != 0) {
    n = 1;
    fuel--;
    p = find(p + 1, 'a');  // <- here
  }
  return n;
}

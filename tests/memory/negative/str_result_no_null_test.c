// expect: error out-of-bounds @ L44
// expect: error permission @ L44
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0078 item 12: the result of a `strchr`-shaped function passed to a string parameter without a null test (the tie's rows stand under `r != NULL`: a null result fails the range row first)
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: two errors at the call: the range row, and the callee's requirement (corrected after the first run: the second error is right, a null pointer has no permission); out-of-bounds (the range row of an own string parameter's root, il-analyst-L's T-S (b) on a hand text)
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

size_t from_param(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  const char *p = find(s, c);
  return my_strlen(p);  // <- here <- here
}

// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/str_result_bodyless.c
// Pins: record 0078 item 12: a function without a body says nothing about the length: a caller claims that the tail it got back is shorter than the string
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: check at the marked line (the contract allows `p == s`)
#include <cerastes.h>
#include <stddef.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))));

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

void from_param(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  const char *p = find(s, 'a');
  if (p != NULL) {
    size_t n = my_strlen(p);
    (void)n;
    CERASTES_CHECK(n < cerastes_strlen(s));  // <- here
  }
}

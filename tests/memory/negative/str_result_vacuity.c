// expect: error check @ L55
// expect: error check @ L65
// expect: error check @ L74
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0078 item 12: no function that uses a result's string atom is vacuous: `check(false)` after the call and the length fails in a parameter's, an array's and a literal's caller
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: `check` at each marked line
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
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  const char *p = find(s, 'a');
  if (p != NULL) {
    size_t n = my_strlen(p);
    (void)n;
    CERASTES_CHECK(false);  // <- here
  }
}

void of_array(void)
{
  char buf[4] = "abc";
  const char *p = tail(buf, 1);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(false);  // <- here
}

void of_literal(void)
{
  const char *p = find("abc", 'b');
  if (p != NULL) {
    size_t n = my_strlen(p);
    (void)n;
    CERASTES_CHECK(false);  // <- here
  }
}

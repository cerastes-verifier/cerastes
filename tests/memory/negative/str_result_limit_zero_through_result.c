// expect: error precondition @ L46
// mode: c23, c++20
// twin: tests/memory/str_result_write_through.c
// Pins: record 0078 item 12, the listed limit (fail closed): over the caller's own string parameter the length is the entry's, so a zero stored through the result before its length is a false alarm (the program is correct)
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: precondition at the call ('an element before its terminator may have been set to 0', il-analyst-L's T-S (e) on a hand text)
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

void f(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  char *p = find(s, 'a');
  if (p != NULL && *p != 0) {
    char c = *p;
    *p = 0;
    size_t n = my_strlen(p);  // <- here
    (void)n;
    CERASTES_CHECK(n == 0);
    *p = c;
  }
}

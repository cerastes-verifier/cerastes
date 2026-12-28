// expect: error out-of-bounds @ L44
// expect: error permission @ L44
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/annotations/string_result.c
// The same caller without the null test: find returns NULL when the character is not there.
// tag::source[]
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

size_t length(const char *s)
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

size_t value_length(const char *line)
    CERASTES_REQUIRES(cerastes_string(line))
    CERASTES_ENSURES(r, cerastes_string(line) && r <= cerastes_strlen(line))
{
  char *p = find(line, ':');
  return length(p);
}
// end::source[]

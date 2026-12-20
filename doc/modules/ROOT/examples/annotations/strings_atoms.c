// expect: verified
// expect: native-ok
// mode: c23, c++20
// The two string atoms and cerastes_strlen: in a requires, an ensures, an invariant and a measure, and as another parameter's range count.
// Derived from tests/memory/str_strlen_index.c, str_term_range_count.c and str_owned_calls_strlen.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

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

char last_of(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
{
  size_t n = my_strlen(s);
  return t[n];
}

void rewrite(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  s[n] = 0;
  if (0 < n) {
    s[0] = 'y';
  }
}
// end::source[]

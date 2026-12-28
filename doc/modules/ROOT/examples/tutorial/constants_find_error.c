// expect: error permission @ L30
// mode: c23, c++20
// The same call on a `const` array: the write through the result is refused.
// Derived from constants_find.c.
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

// tag::source[]
int main()
{
  static const char name[8] = "key:val";
  char *p = find(name, ':');
  if (p != NULL) {
    *p = '=';
  }
  return 0;
}
// end::source[]

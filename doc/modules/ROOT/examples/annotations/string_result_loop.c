// expect: verified
// expect: native-ok
// mode: c23, c++20
// Counting separators: the pointer find returns is declared inside the loop body, and the loop advances an index past it.
// Derived from tests/memory/str_result_loop.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>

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

size_t count_colons(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= PTRDIFF_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && r <= cerastes_strlen(s))
{
  size_t i = 0;
  size_t n = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && n <= i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    const char *p = find(s + i, ':');
    if (p == NULL || *p == 0) {
      break;
    }
    n++;
    i = (size_t)(p - s) + 1;
  }
  return n;
}
// end::source[]

int main(void)
{
  return count_colons("a:b:c") == 2 && count_colons("abc") == 0 ? 0 : 1;
}

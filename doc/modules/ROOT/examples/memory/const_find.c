// expect: verified
// expect: native-ok
// mode: c23, c++20
// A function in the style of strchr takes a pointer to const and returns a pointer that may write; the caller writes into its own buffer.
// Derived from tests/memory/const_conv_find_string.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))))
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

void capitalize(void)
{
  char word[] = "hello";
  char *p = find(word, 'l');
  if (p != NULL) {
    *p = 'L';
  }
}
// end::source[]

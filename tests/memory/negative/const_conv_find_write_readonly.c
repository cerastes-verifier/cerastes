// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_conv_find_string.c
// Pins: a write through `find`'s result into a `static const` array
// Pre-registered from record 0078 items 2, 3 and 13, before any run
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

static const char K[] = "abc";

void f(void)
{
  char *p = find(K, 'b');
  if (p != NULL) {
    *p = 'B';  // <- here
  }
}

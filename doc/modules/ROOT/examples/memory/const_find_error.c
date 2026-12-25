// expect: error permission @ L30
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_find.c
// The same caller with a const array: the pointer find returns points into a const object, which nothing may write.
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
  const char word[] = "hello";
  char *p = find(word, 'l');
  if (p != NULL) {
    *p = 'L';
  }
}
// end::source[]

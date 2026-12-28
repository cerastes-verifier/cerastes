// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: a caller that owns its string writes through the result and takes the length of the string and of the result again
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes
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

void in_owned(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  char *p = find(s, 'a');
  if (p != NULL && *p != 0) {
    *p = 'A';
    size_t n = my_strlen(s);
    (void)n;
    CERASTES_CHECK(n == cerastes_strlen(s));
    size_t k = my_strlen(p);
    (void)k;
    CERASTES_CHECK(k <= cerastes_strlen(s));
  }
}

int main(void)
{
  char word[4] = "aaa";
  in_owned(word);
  return word[0] == 'A' && word[1] == 'a' ? 0 : 1;
}

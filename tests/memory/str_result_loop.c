// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: the way out of `p = find(p + 1, c)` in a loop: a local declared in the loop body over `s + i`
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: the loop's frame over the string and `s + i` as the argument for `s`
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

size_t count(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r <= cerastes_strlen(s))
{
  size_t i = 0;
  size_t n = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && n <= i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    const char *p = find(s + i, c);
    if (p != NULL) {
      size_t k = my_strlen(p);
      (void)k;
      CERASTES_CHECK(k <= cerastes_strlen(s) - i);
      if (k != 0) {
        n++;
      }
    }
    i++;
  }
  return n;
}

int main(void)
{
  return count("abab", 'b') == 4 && count("abc", 'z') == 0 ? 0 : 1;
}

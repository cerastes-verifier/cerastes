// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: the contract on a function that is declared only; callers root the result at a literal and at their own parameter
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes; no run at run time (`find` has no definition here)
#include <cerastes.h>
#include <stddef.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))));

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

size_t from_literal(void)
    CERASTES_ENSURES(r, r <= 3)
{
  const char *p = find("abc", 'b');
  if (p == NULL) {
    return 0;
  }
  return my_strlen(p);
}

void from_param(char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  const char *p = find(s, 'a');
  if (p != NULL) {
    size_t n = my_strlen(p);
    (void)n;
    CERASTES_CHECK(n <= cerastes_strlen(s));
  }
}

int main(void)
{
  char word[4] = "abc";
  size_t a = from_literal();
  from_param(word);
  return a == 2 ? 0 : 1;
}

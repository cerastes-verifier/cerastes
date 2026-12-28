// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: a result that is never NULL, with `cerastes_strlen(r)` in the `ensures`; callers take the length of the tail of a parameter and of literals
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes
#include <cerastes.h>
#include <stddef.h>

const char *tail(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_strlen(r) == cerastes_strlen(s) - i)
{
  return s + i;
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

void of_param(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  const char *p = tail(s, 1);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == cerastes_strlen(s) - 1);
}

size_t of_short_literal(void)
    CERASTES_ENSURES(r, r == 2)
{
  const char *p = tail("abc", 1);
  return my_strlen(p);
}

size_t of_literal(void)
    CERASTES_ENSURES(r, r == 2)
{
  const char *p = tail("wxyz", 2);
  return my_strlen(p);
}

size_t at_the_end(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = tail("abc", 3);
  return my_strlen(p);
}

int main(void)
{
  of_param("abc");
  size_t a = of_short_literal();
  size_t b = of_literal();
  size_t c = at_the_end();
  return a == 2 && b == 2 && c == 0 ? 0 : 1;
}

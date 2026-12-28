// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: the ordering spelled with the sides exchanged and `>=`: `r >= s` and `s + cerastes_strlen(s) >= r`; every root is a string parameter
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes
#include <cerastes.h>
#include <stddef.h>

const char *ge_lower(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r >= s && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_strlen(r) == cerastes_strlen(s))
{
  return s;
}

const char *ge_upper(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && s + cerastes_strlen(s) >= r && cerastes_string(r))
{
  return s;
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

void call_ge_lower(const char *t)
    CERASTES_REQUIRES(cerastes_string(t) && 1 <= cerastes_strlen(t))
    CERASTES_ENSURES(cerastes_string(t))
{
  const char *p = ge_lower(t);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == cerastes_strlen(t));
}

void call_ge_upper(const char *t)
    CERASTES_REQUIRES(cerastes_string(t) && 1 <= cerastes_strlen(t))
    CERASTES_ENSURES(cerastes_string(t))
{
  const char *p = ge_upper(t);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= cerastes_strlen(t));
}

int main(void)
{
  call_ge_lower("abc");
  call_ge_upper("abc");
  return 0;
}

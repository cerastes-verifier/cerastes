// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: the strict spellings of the ordering: `r < s + cerastes_strlen(s)`, `s + cerastes_strlen(s) > r` and `r > s`
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: a strict ordering beside the atom in a body's proof
#include <cerastes.h>
#include <stddef.h>

const char *lt_upper(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r < s + cerastes_strlen(s) && cerastes_string(r))
{
  return s;
}

const char *gt_upper(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && s + cerastes_strlen(s) > r && cerastes_string(r))
{
  return s;
}

const char *gt_lower(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r > s && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_strlen(r) == cerastes_strlen(s) - 1)
{
  return s + 1;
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

void call_lt_upper(const char *t)
    CERASTES_REQUIRES(cerastes_string(t) && 1 <= cerastes_strlen(t))
    CERASTES_ENSURES(cerastes_string(t))
{
  const char *p = lt_upper(t);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= cerastes_strlen(t));
}

void call_gt_upper(const char *t)
    CERASTES_REQUIRES(cerastes_string(t) && 1 <= cerastes_strlen(t))
    CERASTES_ENSURES(cerastes_string(t))
{
  const char *p = gt_upper(t);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= cerastes_strlen(t));
}

void call_gt_lower(const char *t)
    CERASTES_REQUIRES(cerastes_string(t) && 1 <= cerastes_strlen(t))
    CERASTES_ENSURES(cerastes_string(t))
{
  const char *p = gt_lower(t);
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n == cerastes_strlen(t) - 1);
}

int main(void)
{
  call_lt_upper("abc");
  call_gt_upper("abc");
  call_gt_lower("abc");
  return 0;
}

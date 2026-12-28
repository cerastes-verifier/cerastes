// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: a `strchr`-shaped function (a `const char *` parameter, `(char *)(s + i)`, NULL allowed) whose result carries a string atom; callers root the result at their own string parameter, a local array (one caller only: a local array costs about a minute), a literal and a `static const` array, and take its length after a null test
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: `find` reads `p` in `p == NULL ? 0 : my_strlen(p)` (the conditional arm)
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

size_t from_param(const char *t)
    CERASTES_REQUIRES(cerastes_string(t))
    CERASTES_ENSURES(r, cerastes_string(t) && r <= cerastes_strlen(t))
{
  const char *p = find(t, 'l');
  if (p == NULL) {
    return 0;
  }
  return my_strlen(p);
}

size_t from_array(void)
{
  char buf[4] = "hlo";
  char *p = find(buf, 'l');
  if (p == NULL) {
    return 0;
  }
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= 3);
  return n;
}

size_t from_literal(void)
{
  const char *p = find("world", 'r');
  if (p == NULL) {
    return 0;
  }
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= 5);
  return n;
}

static const char K[] = "abc";

size_t from_table(void)
{
  const char *p = find(K, 'b');
  if (p == NULL) {
    return 0;
  }
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= 3);
  return n;
}

size_t absent(void)
{
  const char *p = find("abc", 'z');
  return p == NULL ? 0 : my_strlen(p);
}

int main(void)
{
  size_t a = from_param("hello");
  size_t b = from_array();
  size_t c = from_literal();
  size_t d = from_table();
  size_t e = absent();
  return a == 3 && b == 2 && c == 3 && d == 2 && e == 0 ? 0 : 1;
}

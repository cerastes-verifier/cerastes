// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 12: the C++ spelling `cerastes::string(r)` and `cerastes::strlen(r)` of a result; callers root at a parameter and a literal
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified; UNSURE: the generated cast over the binder, `auto` and braced initializers of the tied local
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(r, cerastes::string(s) && r == cerastes::strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes::strlen(s))
  CERASTES_DECREASES(cerastes::strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(r, cerastes::string(s) && (r == nullptr || (s <= r && r <= s + cerastes::strlen(s) && cerastes::string(r) && cerastes::strlen(r) <= cerastes::strlen(s))))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes::strlen(s))
  CERASTES_DECREASES(cerastes::strlen(s) - i)
  while (s[i] != 0) {
    if (s[i] == c) {
      return (char *)(s + i);
    }
    i++;
  }
  return nullptr;
}

size_t from_param(const char *t)
    CERASTES_REQUIRES(cerastes::string(t))
    CERASTES_ENSURES(r, cerastes::string(t) && r <= cerastes::strlen(t))
{
  auto p = find(t, 'l');
  if (p == nullptr) {
    return 0;
  }
  return my_strlen(p);
}

size_t from_literal()
{
  const char *p{find("world", 'r')};
  if (p == nullptr) {
    return 0;
  }
  size_t n = my_strlen(p);
  (void)n;
  CERASTES_CHECK(n <= 5);
  return n;
}

int main()
{
  return from_param("hello") == 3 && from_literal() == 3 ? 0 : 1;
}

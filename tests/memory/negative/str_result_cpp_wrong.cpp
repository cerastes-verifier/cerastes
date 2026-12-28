// expect: error postcondition @ L46
// mode: c++20
// twin: tests/memory/str_result_cpp.cpp
// Pins: record 0078 item 12: in C++, the result of `find` can be the whole string: a strict bound on its length is off by one
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: postcondition at the second return (a result at `t`)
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
    CERASTES_REQUIRES(cerastes::string(t) && 1 <= cerastes::strlen(t))
    CERASTES_ENSURES(r, cerastes::string(t) && r < cerastes::strlen(t))
{
  auto p = find(t, 'l');
  if (p == nullptr) {
    return 0;
  }
  return my_strlen(p);  // <- here
}

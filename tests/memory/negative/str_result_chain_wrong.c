// expect: error postcondition @ L35
// mode: c23, c++20
// twin: tests/memory/str_result_chain.c
// Pins: record 0078 item 12: two tied calls in a chain: the length claimed is one more than the second tail's
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: postcondition at the return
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

size_t twice(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 3 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - 2)
{
  const char *p = tail(s, 1);
  const char *q = tail(p, 2);
  return my_strlen(q);  // <- here
}

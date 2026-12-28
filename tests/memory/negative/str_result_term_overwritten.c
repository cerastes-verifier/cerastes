// expect: error out-of-bounds @ L34
// mode: c23, c++20
// twin: tests/memory/str_result_write_through.c
// Pins: record 0078 item 12: the terminator of the caller's array is overwritten between the call and the use: the buffer passed is no longer shown to hold a terminator
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: out-of-bounds at the call (record 0075 item 6 (iii), as `str_call_array_no_terminator.c`)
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

void of_array(void)
{
  char buf[4] = "abc";
  const char *p = tail(buf, 1);
  buf[3] = 'x';
  size_t n = my_strlen(p);  // <- here
  (void)n;
}

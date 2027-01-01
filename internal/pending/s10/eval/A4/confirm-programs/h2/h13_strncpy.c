#include <cerastes.h>
#include <stddef.h>
#include <string.h>

// the count is exactly the length: no terminator is written, and the buffer holds none
size_t exact_bad(void)
{
  char b[3];
  strncpy(b, "abc", 3);
  return strlen(b);
}
// the old terminator stays behind the copy: the length is not 2
size_t old_term_bad(void)
    CERASTES_ENSURES(r, r == 2)
{
  char b[6] = "vwxyz";
  strncpy(b, "ab", 2);
  return strlen(b);
}
size_t old_term_ok(void)
    CERASTES_ENSURES(r, r == 5)
{
  char b[6] = "vwxyz";
  strncpy(b, "ab", 2);
  CERASTES_CHECK(b[5] == 0);
  return strlen(b);
}
// a source of unknown length
size_t unknown_bad(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  char b[4];
  strncpy(b, s, 4);
  return strlen(b);
}
int main(void)
{
  return 0;
}

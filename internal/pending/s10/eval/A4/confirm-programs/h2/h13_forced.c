#include <cerastes.h>
#include <stddef.h>
#include <string.h>

// the usual idiom, with the terminator one element too far
size_t forced_bad(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  char b[4];
  size_t k = 4;
  strncpy(b, s, 3);
  b[k] = 0;
  return strlen(b);
}
size_t forced_ok(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  char b[4];
  strncpy(b, s, 3);
  b[3] = 0;
  return strlen(b);
}
int main(void)
{
  return 0;
}

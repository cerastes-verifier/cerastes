#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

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

void up(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  if (s[0] != 0) {
    s[0] = 88;
  }
}

int main(void)
{
  char *b = (char *)malloc(3);
  if (b == NULL) {
    return 0;
  }
  b[0] = 97;
  b[1] = 98;
  b[2] = 0;
  const char *p = find(b, 98);
  size_t n = 0;
  free(b);
  if (p != NULL) {
    n = my_strlen(p);
  }
  return n == 1 ? 0 : 1;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 12: the caller's root is a heap buffer: the result is tied to the `malloc` block, the length is taken and the block is freed
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: the counted block as the root (record 0075 item 6 (iii))
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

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

size_t heap_use(void)
    CERASTES_ENSURES(r, r <= 2)
{
  char *b = (char *)malloc(3);
  if (b == NULL) {
    return 0;
  }
  b[0] = 'a';
  b[1] = 'b';
  b[2] = 0;
  const char *p = find(b, 'b');
  size_t n = 0;
  if (p != NULL) {
    n = my_strlen(p);
  }
  free(b);
  return n;
}

int main(void)
{
  size_t r = heap_use();
  return r == 1 || r == 0 ? 0 : 1;
}

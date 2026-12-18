// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/heap_char_memset_zero.c
// Pins: 0075 item 16 (b): `memset(p, 0, n)` zero-fills, so the claim that the first slot is 1 fails at the check, one error (the wrong-value twin of heap_char_memset_zero.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int cleared(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  memset(p, 0, n);
  int first = p[0];
  CERASTES_CHECK(first == 1);  // <- here
  free(p);
  return first;
}

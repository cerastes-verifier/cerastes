// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_empty_string.c
// Pins: 0075 item 16 (e) (S61 (d) `s61_d_calloc_strlen_wrong_fail`): the claim that the string of a zero-filled block has length 1 fails at the check, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int empty_string(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  size_t len = strlen(p);
  CERASTES_CHECK(len == 1);  // <- here
  (void)len;
  free(p);
  return 0;
}

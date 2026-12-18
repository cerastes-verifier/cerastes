// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_string.c
// Pins: 0075 item 16 (b): the `malloc(8)` block of heap_char_literal_string.c is never freed: `leak` at the function's closing brace, one error (one token per block, whatever the count)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `leak` at the closing brace, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int lit_string(void)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(8);
  if (p == NULL) {
    return -1;
  }
  p[0] = 'a';
  p[1] = 'b';
  p[2] = 'c';
  p[3] = 0;
  size_t len = strlen(p);
  CERASTES_CHECK(len == 3);
  return (int)len;
}  // <- here

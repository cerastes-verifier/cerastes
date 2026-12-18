// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_empty_string.c
// Pins: 0075 item 16 (e) (the string root's permission row): a string call after `free(p)` searches a block that is no longer held: `permission` (the call's row `searches ... for the terminator ... without holding every element up to the end of its buffer`) at the `strlen` call, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: `lifetime` instead (a freed pointer's use; heap_array_read_after_free.c) or both (the first run decides, question 160)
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
  free(p);
  size_t len = strlen(p);  // <- here
  (void)len;
  return 0;
}

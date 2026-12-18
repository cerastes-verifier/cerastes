// expect: error out-of-bounds @ L22
// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/heap_char_build_string.c
// Pins: 0075 item 16 (e) (S61 (d) `s61_d_malloc_strlen_fail`): the terminator store is dropped: the block holds `'a'`, `'b'` and no zero, so `strlen(p)` is not shown to find a terminator: two errors at the call, both rows of it: `out-of-bounds` (the `str_fz` terminator row) and `uninitialized` (`passes p to strlen, whose parameter needs every element of the range it points to to have a value`: the block's later cells hold no value either) (corrected after the first run, question 160: the first expectation was the `out-of-bounds` alone; the run printed both at the call, and a `postcondition` at the return because the program returned `(int)len` under `r == 2`, so it now returns 0; the terminator row alone is heap_char_unterminated_filled.c's)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` and `uninitialized` at the marked line, nothing else (the run on frozen/h printed exactly these two)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int build(int n)
    CERASTES_REQUIRES(3 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 'a';
  p[1] = 'b';
  size_t len = strlen(p);  // <- here
  (void)len;
  free(p);
  return 0;
}

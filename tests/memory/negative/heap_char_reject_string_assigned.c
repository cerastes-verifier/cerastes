// expect: rejected cerastes-string @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_empty_string.c
// Pins: 0075 item 16 (e) (D-H5): a pointer assigned the allocation AFTER its declaration is not a string root (the tie is made at the declaration): the allocation verifies as a range, but the string call `strlen(p)` is refused (`the pointer ... has no declared root`), home M8, as str_reject_arg_local_no_root.c
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-string at the marked line; UNSURE: the line (the string call, as str_reject_arg_local_no_root.c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  char *p;
  p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  size_t len = strlen(p);  // <- here
  free(p);
  return (int)len;
}

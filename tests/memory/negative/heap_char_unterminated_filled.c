// expect: error out-of-bounds @ L31
// mode: c23, c++20
// twin: tests/memory/heap_char_build_string.c
// Pins: 0075 item 16 (e) (S61 (d) `s61_d_malloc_strlen_fail`; the terminator row itself): every slot of a `malloc(n)` block is written `'a'` (a fill loop with the quantified invariant), no slot holds 0, so `strlen(p)` is not shown to find a terminator: `out-of-bounds` at the call (the `str_fz` precondition `the buffer passed as a string is not shown to hold a terminator`), one error; heap_char_unterminated.c is the partly written block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error; UNSURE: `permission` or a second error (the string share is not given back after the failed call)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

CERASTES_PURE bool is_a(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 'a';
}

int filled(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_a, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 'a';
    i++;
  }
  size_t len = strlen(p);  // <- here
  (void)len;
  free(p);
  return 0;
}

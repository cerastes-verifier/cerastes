// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (Audit B, the ghost is the first zero): the ghost is computed on the heap at the call: a zero stored before a later zero gives the earlier length (the alias write and the restoring write are str_ghost_after_alias_write.c and str_ghost_after_restore.c)
// Pre-registered from record 0075 item 6 (iii) and (iv) (Part B), before any run: verifies in both modes; the b3 run split the two other callers into their own files (time), no expect line changed
#include <cerastes.h>
#include <stddef.h>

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

size_t after_zero_store(void)
    CERASTES_ENSURES(r, r == 2)
{
  char buf[6] = {'a', 'b', 'c', 'd', 'e', 0};
  buf[2] = 0;
  CERASTES_CHECK(buf[5] == 0 && buf[2] == 0);
  return my_strlen(buf);
}

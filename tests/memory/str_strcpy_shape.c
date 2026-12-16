// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 4 and 6 (Part V's consumer, strcpy's shape): a read string and an owned range of strlen(src) + 1 elements, a loop that copies through the terminator, the ensures a quantifier over strlen(src) + 1 elements (a count with a constant added); a caller from two local arrays knows dst[1]
// Pre-registered from record 0075 item 4 and 6 (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *dst, const char *src, size_t n)
{
  return !(k < n) || dst[k] == src[k];
}

void copy(char *dst, const char *src)
    CERASTES_REQUIRES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1))
    CERASTES_ENSURES(cerastes_string(src) && cerastes_owns_range(dst, cerastes_strlen(src) + 1) && cerastes_forall(same_at, dst, src, cerastes_strlen(src) + 1))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(src) && cerastes_forall(same_at, dst, src, i))
  CERASTES_DECREASES(cerastes_strlen(src) - i)
  while (src[i] != 0) {
    dst[i] = src[i];
    i++;
  }
  dst[i] = 0;
}

void use_copy(void)
{
  char src[4] = "abc";
  char dst[4] = {0, 0, 0, 0};
  copy(dst, src);
  CERASTES_CHECK(dst[1] == 'b' && dst[3] == 0);
}

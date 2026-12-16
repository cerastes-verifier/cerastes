// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/str_strcpy_shape.c
// Pins: 0075 item 4 (a count with a constant added): the copy loop stops before the terminator is copied: the quantifier over strlen(src) + 1 elements fails at the closing brace
// Pre-registered from record 0075 item 4 (Part B), before any run: postcondition at the marked line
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
}  // <- here

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `strncmp` in vlibc's <string.h>, two string parameters: a result of 0 with `n` above the first string's length implies that the lengths are equal, (`same_start`: the arm of the `ensures` for an `n` past an end), and one with `n` of at least 1 and both strings of at least `n` characters implies that the first characters are (`same_first`: the arm for an `n` within both)
// Pre-registered before any run of this file: verifies in both modes (string_strcmp_string.c's shape, 42 to 65 s)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int same_start(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || n <= cerastes_strlen(a) || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strncmp(a, b, n);
}

int same_first(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && 1 <= n && n <= cerastes_strlen(a) && n <= cerastes_strlen(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || a[0] == b[0]))
{
  return strncmp(a, b, n);
}

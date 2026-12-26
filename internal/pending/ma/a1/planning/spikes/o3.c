#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <cerastes.h>
// stands for __builtin_mul_overflow(size_t, size_t, size_t *)
bool mul_ovf_size(size_t a, size_t b, size_t *res CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*res))
    CERASTES_ENSURES(r, cerastes_owns(*res) &&
        r == ((unsigned __int128)a * b > SIZE_MAX) &&
        *res == (((unsigned __int128)a * b) & 18446744073709551615ull))
{
  unsigned __int128 e = (unsigned __int128)a * b;
  *res = (size_t)(e & 18446744073709551615ull);
  return e > SIZE_MAX;
}
// OpenSSL's OSSL_SAFE_MATH_MULU(size_t, size_t, SIZE_MAX), as written there: the last line wraps
size_t safe_mul_size_t(size_t a, size_t b, int *err)
    CERASTES_REQUIRES(cerastes_owns(*err))
    CERASTES_ENSURES(r, cerastes_owns(*err) && ((unsigned __int128)a * b <= SIZE_MAX ? r == a * b : true))
{
  size_t r;
  if (!mul_ovf_size(a, b, &r)) {
    return r;
  }
  *err |= 1;
  return a * b;
}

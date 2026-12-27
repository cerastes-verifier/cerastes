#include <stdbool.h>
#include <stdint.h>
#include <cerastes.h>
// stands for __builtin_mul_overflow(int64_t, int64_t, int64_t *)
bool mul_ovf_i64(int64_t a, int64_t b, int64_t *res CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*res))
    CERASTES_ENSURES(r, cerastes_owns(*res) &&
        r == ((__int128)a * b < INT64_MIN || (__int128)a * b > INT64_MAX) &&
        (!r ? *res == (__int128)a * b : true))
{
  __int128 e = (__int128)a * b;
  *res = (int64_t)(((e + ((__int128)1 << 63)) & 18446744073709551615ull) - ((__int128)1 << 63));
  return e < INT64_MIN || e > INT64_MAX;
}
// OpenSSL's OSSL_SAFE_MATH_MULS(int64, int64_t, INT64_MIN, INT64_MAX)
int64_t safe_mul_int64(int64_t a, int64_t b, int *err)
    CERASTES_REQUIRES(cerastes_owns(*err))
    CERASTES_ENSURES(r, cerastes_owns(*err) &&
        (INT64_MIN <= (__int128)a * b && (__int128)a * b <= INT64_MAX ? r == (__int128)a * b : (r == INT64_MIN || r == INT64_MAX)))
{
  int64_t r;
  if (!mul_ovf_i64(a, b, &r)) {
    return r;
  }
  *err |= 1;
  return (a < 0) ^ (b < 0) ? INT64_MIN : INT64_MAX;
}

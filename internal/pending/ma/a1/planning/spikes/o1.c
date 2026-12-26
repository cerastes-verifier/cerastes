#include <stdbool.h>
#include <limits.h>
#include <cerastes.h>
// stands for __builtin_add_overflow(int, int, int *): its body is what the encoder would write in line
bool add_ovf_int(int a, int b, int *res CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*res))
    CERASTES_ENSURES(r, cerastes_owns(*res) && r == ((long long)a + b < INT_MIN || (long long)a + b > INT_MAX) &&
                        *res == (((long long)a + b + 2147483648LL) & 4294967295LL) - 2147483648LL)
{
  long long e = (long long)a + b;
  *res = (int)(((e + 2147483648LL) & 4294967295LL) - 2147483648LL);
  return e < INT_MIN || e > INT_MAX;
}
// OpenSSL's OSSL_SAFE_MATH_ADDS(int, int, INT_MIN, INT_MAX), as written there
int safe_add_int(int a, int b, int *err)
    CERASTES_REQUIRES(cerastes_owns(*err))
    CERASTES_ENSURES(r, cerastes_owns(*err) &&
        (INT_MIN <= (long long)a + b && (long long)a + b <= INT_MAX ? r == a + b : r == (a < 0 ? INT_MIN : INT_MAX)))
{
  int r;
  if (!add_ovf_int(a, b, &r)) {
    return r;
  }
  *err |= 1;
  return a < 0 ? INT_MIN : INT_MAX;
}

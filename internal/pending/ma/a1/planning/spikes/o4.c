#include <stdbool.h>
#include <limits.h>
#include <cerastes.h>
// the shape the encoder would build in line for __builtin_add_overflow(a, b, res): the flag is decided before the store, the two arms store and yield
bool add_ovf_shape(int a, int b, int *res CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*res))
    CERASTES_ENSURES(r, cerastes_owns(*res) && r == ((long long)a + b < INT_MIN || (long long)a + b > INT_MAX) &&
                        (!r ? *res == (long long)a + b : true))
{
  return (INT_MIN <= (long long)a + b && (long long)a + b <= INT_MAX)
             ? (*res = (int)((long long)a + b), false)
             : (*res = (int)((((long long)a + b + 2147483648LL) & 4294967295LL) - 2147483648LL), true);
}
// the target is also an operand: sum = sum + x
bool acc(int *sum, int x)
    CERASTES_REQUIRES(cerastes_owns(*sum))
    CERASTES_ENSURES(r, cerastes_owns(*sum))
{
  return (INT_MIN <= (long long)*sum + x && (long long)*sum + x <= INT_MAX)
             ? (*sum = (int)((long long)*sum + x), false)
             : (*sum = (int)((((long long)*sum + x + 2147483648LL) & 4294967295LL) - 2147483648LL), true);
}

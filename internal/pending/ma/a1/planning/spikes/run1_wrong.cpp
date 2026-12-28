#include <cerastes.h>
int ctz_spec(const unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 30 && ((x >> r) & 1u) == 1u && x % (1u << r) == 0)
{
    return __builtin_ctz(x);
}
bool add_spec(const int a, const int b, int* const res)
    CERASTES_REQUIRES(cerastes_owns(*res))
    CERASTES_ENSURES(r, cerastes_owns(*res) && r == ((long long)a + b < -2147483648LL || (long long)a + b > 2147483647LL) &&
                        *res == (((long long)a + b + 2147483648LL) & 4294967295LL) - 2147483648LL)
{
    return __builtin_add_overflow(a, b, res);
}
int main()
{
    unsigned in[8] = {1u, 2u, 8u, 0x80000000u, 0xFFFFFFFFu, 0x00010000u, 12345u, 0xFFFF0000u};
    for (int i = 0; i < 8; ++i) {
        ctz_spec(in[i]);
    }
    int vals[6] = {0, 1, -1, 2147483647, -2147483647 - 1, 123456789};
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 6; ++j) {
            int r = 0;
            add_spec(vals[i], vals[j], &r);
        }
    }
    return 0;
}

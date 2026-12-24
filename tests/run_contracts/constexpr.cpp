// expect: rejected cerastes-unsupported_declaration @ L9
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L21
// run-contracts: ok
// A `constexpr` function with contracts in a constant expression: nothing is judged there (the mark is thread-local).
#include <cerastes.h>

constexpr int twice(const int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + n)
{
    return 2 * n;
}

static_assert(twice(2) == 4);
constexpr int six = twice(3);

int main()
{
    int v = twice(4);
    CERASTES_CHECK(six == 6 && v == 8);
    return six == 6 && v == 8 ? 0 : 1;
}

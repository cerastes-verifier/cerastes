// expect: verified
// expect: native-ok
// run-contracts: ok
// `n == 0 || cerastes_owns_range(p, n)` with `(nullptr, 0)`: the atom is not reached, in either spelling.
#include <cerastes.h>

int sum_c(const int* p, const int n)
    CERASTES_REQUIRES(n == 0 || cerastes_reads_range(p, n))
    CERASTES_REQUIRES(n >= 0)
{
    return n == 0 ? 0 : p[0];
}

int sum_cpp(const int* p, const int n)
    CERASTES_REQUIRES(n == 0 || cerastes::reads_range(p, n))
    CERASTES_REQUIRES(n >= 0)
{
    return n == 0 ? 0 : p[0];
}

int main()
{
    return sum_c(nullptr, 0) == 0 ? sum_cpp(nullptr, 0) : 1;
}

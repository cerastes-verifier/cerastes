// expect: rejected undefined_identifier @ L10
// expect: native-ok
// run-contracts: ok
// `cerastes verify` does not accept a contract that names its own function; an ordinary compiler does, in a class. The clause inside
// the clause is not judged, so the program ends.
#include <cerastes.h>

struct counter {
    static int count(const int n)
        CERASTES_REQUIRES(n >= 0 && (n == 0 || count(n - 1) == n - 1))
        CERASTES_ENSURES(r, r == n && (n == 0 || count(n - 1) == n - 1))
    {
        return n == 0 ? 0 : 1 + count(n - 1);
    }
};

int main()
{
    CERASTES_CHECK(counter::count(40) == 40);
    return 0;
}

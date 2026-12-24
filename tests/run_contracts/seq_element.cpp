// expect: verified
// expect: native-ok
// run-contracts: ok
// An element of a ghost sequence stands as zero (record 0008, "Amended by S17", item 4), from each operation that gives one:
// each division here is safe for the real element, 5, and for 0, and not for 1.
#include <cerastes.h>

void at_unknown(const int i)
    CERASTES_REQUIRES(i == 0)
    CERASTES_ENSURES(10 / (1 - cerastes::seq<int>(5)[cerastes_old(i)]) == -2)
{
    (void)i;
}

int main()
{
    CERASTES_CHECK(10 / (1 - cerastes_seq_at(cerastes_seq_of(int, 5), 0)) == -2);
    CERASTES_CHECK(10 / (1 - cerastes::seq<int>(5)[0]) == -2);
    CERASTES_CHECK(10 / (1 - cerastes::seq<int>(5).front()) == -2);
    CERASTES_CHECK(10 / (1 - cerastes::seq<int>(5).back()) == -2);
    at_unknown(0);
    return 0;
}

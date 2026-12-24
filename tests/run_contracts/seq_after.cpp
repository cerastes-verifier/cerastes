// expect: error check @ L10
// twin: tests/run_contracts/seq.cpp
// run-contracts: ok
// What is lost: the same false conjunct after the sequence: the mark is set before it is read. `cerastes verify` rejects it.
#include <cerastes.h>

int main()
{
    int n = 3;
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2 && n == 2);
    return n == 3 ? 0 : 1;
}

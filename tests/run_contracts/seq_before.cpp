// expect: error check @ L11
// twin: tests/run_contracts/seq.cpp
// run-contracts: 1 stops assert @ L11
// run-contracts: 2 stops assert @ L11
// A conjunct that is false before the sequence is reported.
#include <cerastes.h>

int main()
{
    int n = 3;
    CERASTES_CHECK(n == 2 && cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2);
    return n == 3 ? 0 : 1;
}

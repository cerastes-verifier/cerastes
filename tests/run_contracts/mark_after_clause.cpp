// expect: rejected cerastes-spec_call_in_code @ L13
// expect: rejected cerastes-spec_call_in_code @ L14
// expect: rejected cerastes-spec_call_in_code @ L15
// run-contracts: ok
// The mark does not outlive its clause (record 0008, "Amended by S17", item 3): an atom called from ordinary code, which
// `cerastes verify` refuses, is true after a clause that set the mark.
#include <cerastes.h>

int main()
{
    int x = 0;
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2);
    bool cpp_owned = cerastes::owns(x);
    bool c_owned = cerastes_owns(x);
    return cpp_owned && c_owned && cerastes_live(&x) ? 0 : 1;
}

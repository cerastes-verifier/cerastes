// expect: verified
// expect: native-ok
// run-contracts: 1 refused was not declared in this scope @ L11
// run-contracts: 2 refused was not declared in this scope @ L11
// A ghost variable does not exist in a compiled program.
#include <cerastes.h>

int main()
{
    CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_of(int, 1));
    CERASTES_CHECK(cerastes_seq_len(s) == 1);
    return 0;
}

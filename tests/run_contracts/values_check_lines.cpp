// expect: error check @ L11
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 stops assert @ L11
// run-contracts: 2 stops assert @ L11
// A clause over several lines: the violation names the first line, the one of the macro's use.
#include <cerastes.h>

int main()
{
    int n = 1;
    CERASTES_CHECK(n > 0 &&
                   n > 1);
    return n == 1 ? 0 : 1;
}

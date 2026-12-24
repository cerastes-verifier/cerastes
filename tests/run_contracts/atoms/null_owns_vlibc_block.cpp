// expect: rejected cerastes-unsupported_annotation @ L9
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes_owns_vlibc_block(p)` over a null pointer (vlibc's own atom, which `cerastes verify` refuses in a program's contract).
#include <cerastes.h>

int f(int* p)
    CERASTES_REQUIRES(cerastes_owns_vlibc_block(p))
{
    return 1;
}

int main()
{
    return f(nullptr);
}

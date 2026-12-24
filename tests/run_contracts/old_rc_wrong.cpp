// expect: error postcondition @ L18
// twin: tests/run_contracts/old_rc.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L15
// Mutation: the count is not decremented, so it is not one below the entry count; the conjunct in front of the unknown is reported.
#include <cerastes.h>
#include <stdlib.h>

struct block {
    int n;
};

void release(block* const p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 1 < p->n && p->n < 100)
    CERASTES_ENSURES(cerastes_owns_block(p) && p->n < 2 && p->n < cerastes_old(p->n))
{
    p->n = p->n;
}

int main()
{
    block* p = static_cast<block*>(calloc(1, sizeof(block)));
    if (p == nullptr) {
        abort();
    }
    p->n = 3;
    release(p);
    free(p);
    return 0;
}

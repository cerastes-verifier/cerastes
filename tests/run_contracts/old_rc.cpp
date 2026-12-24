// expect: verified
// expect: native-ok
// run-contracts: ok
// A reference count that frees at zero. In the postcondition an unknown (the entry value of the count) chooses the arm that reads
// the block; after the last release the block is gone, and the atom behind the unknown is false, so nothing is read.
#include <cerastes.h>
#include <stdlib.h>

struct block {
    int n;
};

void release(block* const p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 < p->n && p->n < 100)
    CERASTES_ENSURES(cerastes_old(p->n) > 1 ? cerastes_owns_block(p) && p->n > 0 && p->n == cerastes_old(p->n) - 1 : true)
{
    const int n = p->n - 1;
    p->n = n;
    if (n == 0) {
        free(p);
    }
}

void release_cpp(block* const p)
    CERASTES_REQUIRES(cerastes::owns_block(p) && 0 < p->n && p->n < 100)
    CERASTES_ENSURES(cerastes_old(p->n) > 1 ? cerastes::owns_block(p) && p->n > 0 && p->n == cerastes_old(p->n) - 1 : true)
{
    const int n = p->n - 1;
    p->n = n;
    if (n == 0) {
        free(p);
    }
}

int main()
{
    block* p = static_cast<block*>(calloc(1, sizeof(block)));
    block* q = static_cast<block*>(calloc(1, sizeof(block)));
    if (p == nullptr || q == nullptr) {
        abort();
    }
    p->n = 2;
    q->n = 1;
    release(p);
    release(p);
    release_cpp(q);
    return 0;
}

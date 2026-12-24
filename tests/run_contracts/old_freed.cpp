// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L40
// run-contracts: ok
// The same program over a block of 1 MB, which the C library maps by itself and unmaps when it is freed (both blocks are allocated
// before either is freed, since the library raises its threshold at the first free): a read of it after the free crashes. An atom
// that answered true behind the unknown would read it. `cerastes verify` cannot allocate so large a block (old_rc.cpp is verified).
#include <cerastes.h>
#include <stdlib.h>

struct block {
    int n;
    int pad[262144];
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

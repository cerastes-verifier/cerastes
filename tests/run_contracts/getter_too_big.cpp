// expect: error precondition @ L41
// twin: tests/run_contracts/getter.cpp
// run-contracts: 1 stops pre @ L25
// run-contracts: 2 stops pre @ L25
// Mutation: the cell holds 1000, so the getter in the precondition of `cell_inc` is not below 1000.
#include <cerastes.h>
#include <stdlib.h>

struct cell {
    int x;
};

CERASTES_PREDICATE bool cell_owned(cell* c)
{
    return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(cell* c)
    CERASTES_REQUIRES(cell_owned(c))
{
    return cerastes_unfolding(cell_owned(c), c->x);
}

void cell_inc(cell* const c)
    CERASTES_REQUIRES(cell_owned(c) && cell_value(c) < 1000)
    CERASTES_ENSURES(cell_owned(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + 1)
{
    CERASTES_UNFOLD(cell_owned(c));
    c->x += 1;
    CERASTES_FOLD(cell_owned(c));
}

int main()
{
    cell* c = static_cast<cell*>(malloc(sizeof(cell)));
    if (c == nullptr) {
        abort();
    }
    c->x = 1000;
    CERASTES_FOLD(cell_owned(c));
    cell_inc(c);
    CERASTES_UNFOLD(cell_owned(c));
    free(c);
    return 0;
}

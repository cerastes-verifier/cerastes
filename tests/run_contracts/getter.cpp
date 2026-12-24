// expect: verified
// expect: native-ok
// run-contracts: ok
// A getter in contracts: `cerastes_unfolding` is the plain read at run time and `cerastes_old_value` is an unknown.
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
    c->x = 7;
    CERASTES_FOLD(cell_owned(c));
    cell_inc(c);
    CERASTES_UNFOLD(cell_owned(c));
    CERASTES_CHECK(c->x == 8);
    free(c);
    return 0;
}

// expect: error permission @ L30
// expect: error lifetime @ L47
// expect: internal-note internal check: Silicon's own check of the precondition of `first_fn` @ L49
// mode: c23, c++20
// twin: tests/memory/fnptr_result_after_fill_tied.c
// Pins: 0088 items 2a, 2c and 2e (E14, second form: a declared-only function): the contract of `fill` returns `*b->pp`
// without the tie, so after the call the stored `neg` may be the function that `*c` calls: the user's `permission` and
// `lifetime`, and Silicon's own check of the precondition of `first_fn`, which fails beside them, as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `permission` at the `ensures` of `fill`, `lifetime` at the early `return` (first written at the `if` above it and corrected
// after a run on the base), and one internal note at the call
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x) CERASTES_ENSURES(r, r >= 0);
typedef int plain_fn(int x);
static int neg(int x)
{
    (void)x;
    return -1;
}

struct box
{
    plain_fn** pp;
};

void fill(struct box* b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->pp != NULL && cerastes_owns(*b->pp))
    CERASTES_ENSURES(cerastes_owns(*b) && b->pp != NULL && cerastes_owns(*b->pp));

first_fn** where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static first_fn* s;
    return &s;
}

int use(void)
{
    first_fn** c = where();
    plain_fn* mine = NULL;
    struct box b = {&mine};
    fill(&b);
    *b.pp = neg;
    if (*c == NULL)
    {
        return 0;
    }
    int r = (*c)(1);
    CERASTES_CHECK(r >= 0);
    return r;
}

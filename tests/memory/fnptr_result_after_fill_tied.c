// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E14, second form), its repaired twin: `fill` says that it returns the object `b->pp` that it took
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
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
    CERASTES_ENSURES(cerastes_owns(*b) && b->pp != NULL && b->pp == cerastes_old(b->pp) && cerastes_owns(*b->pp));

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

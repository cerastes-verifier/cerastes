// expect: error out-of-bounds @ L27
// expect: internal-note internal check: Silicon's own check of the precondition of `sinki` @ L27
// mode: c23, c++20
// twin: tests/memory/call_member_address_last_element.c
// Pins: 0088 items 2a, 2c and 2e (E13): `sinki(&p[n].x);`, a member of an element past the range passed to a call: the
// user's `out-of-bounds`, and Silicon's own check of the precondition of `sinki`, which fails beside it, as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `out-of-bounds` at the call and one internal note there
#include <cerastes.h>

struct P
{
    int x;
    int y;
};

void sinki(int*)
{
    (void)0;
}

void f(struct P* p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
    (void)n;
    sinki(&p[n].x);
}

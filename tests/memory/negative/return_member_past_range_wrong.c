// expect: error out-of-bounds @ L21
// expect: internal-note internal check: the pointer a function returns is well-formed @ L21
// mode: c23, c++20
// twin: tests/memory/return_member_of_range_element.c
// Pins: 0088 items 2a, 2c and 2e (E13): `return &p[3].x;` past the range: the user's `out-of-bounds`, and the check that the
// returned pointer is well-formed, which fails beside it, as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `out-of-bounds` at the `return` and one internal note there
#include <cerastes.h>

struct P
{
    int x;
    int y;
};

int* f(struct P* p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
    return &p[3].x;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0088 item 1c: the negated ordering in the `ensures` of a function without a body has C's order, so a caller that passes two
// members of one structure in their declared order learns `r == 1` (until M4.8 the two blocks were in no order, so nothing followed)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct S
{
    char x[1];
    char y[1];
};

bool le(char* a, char* b)
    CERASTES_ENSURES(r, r == 1 || !(a <= b));

int main(void)
{
    struct S s = {{0}, {0}};
    bool r = le(&s.x[0], &s.y[0]);
    CERASTES_CHECK(r);
    (void)!r;
    return 0;
}

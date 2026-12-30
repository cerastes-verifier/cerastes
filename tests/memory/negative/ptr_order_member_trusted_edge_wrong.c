// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_trusted.c
// Pins: record 0088 item 1a: one past the end of the earlier member against the start of the later one is undecided (padding), so the
// caller of the trusted `le` does not learn `r == 1`
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): one `check` error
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
    bool r = le(&s.x[1], &s.y[0]);
    CERASTES_CHECK(r);
    (void)!r;
    return 0;
}

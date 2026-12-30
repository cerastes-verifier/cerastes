// expect: error out-of-bounds @ L13
// expect: frontend-warning pointer_outside_base_object @ L13
// mode: c23, c++20
// twin: tests/memory/ch2o_pointer_one_past_array.c
// Pins: CH2O p.103 (6.3.3), undefined: `a + 15` of an `int a[10]` is formed
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int a[10] = {0};
    (void)(a + 15);
    return 0;
}

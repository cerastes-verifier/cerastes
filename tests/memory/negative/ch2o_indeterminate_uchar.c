// expect: error uninitialized @ L13
// mode: c23, c++20
// twin: tests/memory/ch2o_uchar_initialized.c
// Pins: CH2O p.34 (2.6.1), undefined in CH2O: a use of an indeterminate `unsigned char` whose address is taken (the thesis writes `&i;`, which draws a warning)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    unsigned char i;
    (void)&i;
    return i + 0;
}

// the macro name used in two initializers on one line; macro of a header (program header)
#include "m6.h"
char a[] = HDR;
int main(void)
{
    return a[0] - 'h';
}

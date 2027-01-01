#include <cerastes.h>
#define N 5
#define NAME "N"
#pragma push_macro(NAME)
#undef N
#define N 0
#pragma pop_macro(NAME)
int main(void)
{
    int a[1] = {0};
    return a[N];
}

#include <cerastes.h>
#define N 5
#pragma push_macro(L"N")
#undef N
#define N 0
#pragma pop_macro(L"N")
int main(void)
{
    int a[1] = {0};
    return a[N];
}

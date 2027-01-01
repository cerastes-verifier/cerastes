#include <cerastes.h>
int main(void)
{
    int a[13] = {0};
    return a[sizeof(L"éx")] ;
}

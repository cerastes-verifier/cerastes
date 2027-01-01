#include <cerastes.h>
#pragma diag_suppress 161
#pragma scalar_storage_order big-endian
struct s { int v; };
#pragma scalar_storage_order default
int main(void)
{
    int a[2] = {0, 0};
    struct s x = {1};
    unsigned char b[4] = {0, 0, 0, 0};
    b[0] = *(unsigned char*)&x;
    return a[b[0]] ;
}

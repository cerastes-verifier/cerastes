#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define PICK() CAT
#define OBJ CAT
#define X_32767 1
#define X_0x7fff 2
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return PICK()(X_, SHRT_MAX);
}

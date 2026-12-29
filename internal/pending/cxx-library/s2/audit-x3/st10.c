#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
struct T { char b[sizeof(XS(SHRT_MAX))]; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return sizeof(struct T) == 6;
}

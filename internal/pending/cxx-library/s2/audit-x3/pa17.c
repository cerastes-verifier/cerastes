#include <cerastes.h>
#include <limits.h>
#define EAT(...) 2, 
#define SND_(a, b, ...) b
#define SND(...) SND_(__VA_ARGS__)
#define ISP(x) SND(EAT x 5, 7)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ISP(INT_MIN) != 0;
}

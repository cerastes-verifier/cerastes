#include <cerastes.h>
#include <ctype.h>
#define SEL(a, b, ...) b
#define PROBE toupper
#define HAS_(x) SEL x
#if defined(toupper)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}

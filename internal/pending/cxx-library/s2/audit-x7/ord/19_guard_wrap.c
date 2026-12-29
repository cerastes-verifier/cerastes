#include <cerastes.h>
#include <ctype.h>
#ifndef TO_LOWER
#define TO_LOWER(c) tolower(c)
#endif
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#if defined(MAX_PATH) && MAX_PATH > 255
#define LONG_PATHS 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return LONG_PATHS;
}

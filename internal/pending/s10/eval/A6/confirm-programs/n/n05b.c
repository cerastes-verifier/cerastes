#include <string.h>
int main(void)
{
#ifndef strlcpy
    return 0;
#else
    return 5;
#endif
}

#include <string.h>
int main(void)
{
#ifdef memcpy
    return 5;
#else
    return 0;
#endif
}

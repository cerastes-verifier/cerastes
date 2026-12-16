#include <cerastes.h>
#include <stddef.h>
int my_f(void* p, size_t n)
    CERASTES_REQUIRES(true)
{
    return (int)n;
}

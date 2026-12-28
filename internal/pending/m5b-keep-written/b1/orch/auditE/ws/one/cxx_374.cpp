#include <cerastes.h>
#define SV_(...) #__VA_ARGS__
#define XV(...) SV_(__VA_ARGS__)
#define V(a, ...) a __VA_OPT__(, __VA_ARGS__)
unsigned long f(void) CERASTES_ENSURES(r, r == 10)
{
    char b[sizeof(XV(V( a , b , c )))];
    return sizeof(b);
}

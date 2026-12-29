#include <cerastes.h>
#include <arpa/inet.h>
#define C2(a, b) a##b
#define CAT(...) C2(__VA_ARGS__)
#define myhtons(x) 1
#define my__bswap_16(x) 2
#define OBJ CAT
#define PREFIX my
#define CALL(m, ...) m(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CALL(OBJ, PREFIX, htons(3));
}

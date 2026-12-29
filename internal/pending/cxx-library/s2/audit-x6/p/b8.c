#include <cerastes.h>
#include <arpa/inet.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define E()
#define E2()
#define DEFER(x) x E2()
#define EVAL(x) x
#define ID(x) x
#define myhtons(x) 1
#define my__bswap_16(x) 2
#define PV(a, ...) a ## __VA_OPT__(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return PV(my, htons(3));
}

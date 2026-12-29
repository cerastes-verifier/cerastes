// expect: rejected cerastes-config_macro_read @ L20
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_own_htons.c
// Pins: record 0011 (6), the names that `-O` defines: Audit X6's b3.c, the name `htons` itself formed by a paste.  Native binary: 1 at -O0 as claimed and 2 at -O2.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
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
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(my, C2(hto, ns)(3));
}

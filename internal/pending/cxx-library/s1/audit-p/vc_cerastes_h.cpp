#include <vlibc/cstdlib>
#ifdef CERASTES_H
#define K 1
#else
#define K 2
#include <cerastes.h>
#endif
int f() CERASTES_ENSURES(r, r == 1)
{
    return K;
}
int main() { return f(); }

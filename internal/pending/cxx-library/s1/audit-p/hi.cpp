#include <cstdlib>
#include <cerastes.h>
#if __has_include(<vlibc/cstdlib>)
#define K 1
#else
#define K 2
#endif
int f() CERASTES_ENSURES(r, r == 1)
{
    return K;
}
int main() { return f(); }

#include <cstdlib>
#import <stdlib.h>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 4)
{
    return sizeof(abs(1L));
}
int main() { return f(); }

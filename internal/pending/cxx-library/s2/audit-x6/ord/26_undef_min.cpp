#include <cerastes.h>
#include <climits>
#include <cassert>
#include <cstdint>
#include <atomic>
#include <algorithm>
#undef assert
#define assert(x) ((void)0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}

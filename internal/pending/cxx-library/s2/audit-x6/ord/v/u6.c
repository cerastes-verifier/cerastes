#include <cerastes.h>
#define SUFFIX_f 1
#define PICK(f) SUFFIX_##f
#define TWO(a) a##_t
int x = PICK(f);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}

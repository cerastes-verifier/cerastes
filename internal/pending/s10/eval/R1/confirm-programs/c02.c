#include <cerastes.h>
typedef int H __attribute__((mode(HI)));
int main(void)
{
    H h = 0;
    return sizeof h == 2 ? 0 : 1;
}

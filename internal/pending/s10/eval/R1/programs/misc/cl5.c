#include <cerastes.h>
int main(void)
{
    int *p = &(int){2};
    int r = *p;
    return r - 2;
}

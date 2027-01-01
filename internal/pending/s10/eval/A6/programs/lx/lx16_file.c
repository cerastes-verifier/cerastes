#include <cerastes.h>
int main(void)
{
    int a[200] = {0};
    return a[sizeof(__FILE__)];
}

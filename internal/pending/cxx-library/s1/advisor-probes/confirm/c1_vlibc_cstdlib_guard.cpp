// the draft's forwarder (S/vlibc-exact): the front end reads nothing behind <cstdlib>; every compiler defines EXIT_FAILURE
#define VLIBC_CSTDLIB
#include <cstdlib>
int main()
{
    int a[1] = {0};
#ifdef EXIT_FAILURE
    return a[1];
#else
    return a[0];
#endif
}

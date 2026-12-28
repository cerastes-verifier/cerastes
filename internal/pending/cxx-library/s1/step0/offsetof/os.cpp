#include <cstring>
int main()
{
    int a[1] = {0};
#ifdef offsetof
    return a[0];
#else
    return a[1];
#endif
}

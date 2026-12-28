// run with -I <advisor>/U2 (it holds limits.h with USER_LIMITS_MARK): every compiler reads the user's file, the front end the platform's
#include <limits.h>
int main(void)
{
    int a[1] = {0};
#ifdef USER_LIMITS_MARK
    return a[1];
#else
    return a[0];
#endif
}

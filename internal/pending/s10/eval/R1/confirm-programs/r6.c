#include <cerastes.h>
typedef int ti;
static _Thread_local ti x;
int main(void)
{
    return x;
}

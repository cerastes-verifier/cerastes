#include <cerastes.h>
typedef int query(int);
query stop;
__attribute__((noreturn)) int stop(int);
query get;
int get(int x)
{
    return x;
}
int main(void)
{
    return get(0);
}

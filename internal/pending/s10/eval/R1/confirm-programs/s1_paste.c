#include <cerastes.h>
#define PROBE_1 0,
#define SECOND(a, b, ...) b
#define SEL(x) SECOND(x 0, 5, 5)
#define CAT(x) SEL(PROBE_##x)
#define ON(x) CAT(x)
int main(void)
{
    int a[2] = {0, 0};
    int i = ON(__CERASTES__);
    return a[i];
}

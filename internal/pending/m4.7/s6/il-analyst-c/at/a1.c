#include <cerastes.h>
#include <stddef.h>
void f(void)
{
    int x = 0;
    CERASTES_CHECK(&x != NULL);
}

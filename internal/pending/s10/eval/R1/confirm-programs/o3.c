#include <cerastes.h>
#include <stdlib.h>
void drop(CERASTES_OWNING int *p);
__typeof__(drop) peek;
int main(void)
{
    int *q = malloc(sizeof *q);
    if (q == NULL)
    {
        return 0;
    }
    peek(q);
    return 0;
}

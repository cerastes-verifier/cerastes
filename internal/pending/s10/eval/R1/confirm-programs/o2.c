#include <cerastes.h>
#include <stdlib.h>
typedef void fn(int *);
fn peek;
fn drop;
void peek(int *p) CERASTES_REQUIRES(p != NULL);
void drop(CERASTES_OWNING int *p);
int main(void)
{
    int *q = malloc(sizeof *q);
    if (q == NULL)
    {
        return 0;
    }
    peek(q);
    free(q);
    return 0;
}

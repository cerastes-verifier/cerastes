#include <cerastes.h>
#include <stdlib.h>
typedef void fn(int *);
fn drop;
fn peek;
void drop(CERASTES_OWNING int *p);
void peek(int *p) CERASTES_REQUIRES(p != NULL);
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

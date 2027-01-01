#include <cerastes.h>
#include <stdlib.h>
void rel(int *p)
CERASTES_REQUIRES(cerastes_owns_block(p))
{
    free(p);
}
struct two
{
    int a;
    int b;
};
int main(void)
{
    int x = 1;
    struct two *s = (struct two *)malloc(sizeof(struct two));
    if (s == NULL)
    {
        return 0;
    }
    s->a = 1;
    s->b = 2;
    rel(&s->b);
    return 0;
}

#include <cerastes.h>
#include <stddef.h>

struct s
{
    int a[2];
    int n;
};

void fire(void) CERASTES_ENSURES(true);
int* get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

static void helper(void)
{
    static int h = 0;
    h = 1;
}

int next(void)
{
    static int arr[3];
    static int m[2][3];
    static struct s rec[2];
    static struct s one;
    helper();
    fire();
    int* p = get();
    arr[0] = 1;
    m[1][2] = 3;
    rec[1].n = 2;
    one.a[1] = 4;
    return one.n;
}

int main(void)
{
    static int mine = 0;
    fire();
    mine = next();
    return 0;
}

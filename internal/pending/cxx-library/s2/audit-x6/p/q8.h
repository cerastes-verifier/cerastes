static int add1(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int apply(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
    int (*toupper)(int) = add1;
    return toupper
        (x);
}

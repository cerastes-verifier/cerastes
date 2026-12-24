inline int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *p = (int *)calloc(1, sizeof(int));
    return p;
}

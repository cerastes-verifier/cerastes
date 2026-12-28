extern int *const *gt;
static int boom = (*gt[0] = 99, 0);
int use_boom() { return boom; }

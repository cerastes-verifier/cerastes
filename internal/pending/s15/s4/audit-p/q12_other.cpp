extern int *const *const pt;
static int boom = (*pt[0] = 99, 0);
int use_boom() { return boom; }

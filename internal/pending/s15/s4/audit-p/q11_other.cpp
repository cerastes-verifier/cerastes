struct H { int *m; int n; };
extern const H *const ph;
static int boom = (*ph->m = 99, 0);
int use_boom() { return boom; }

struct H { int *m; int n; };
extern const H *ga;
static int boom = (*ga[1].m = 99, 0);
int use_boom() { return boom; }

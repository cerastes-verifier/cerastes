// the other translation unit of q01/q03: a dynamic initializer that writes `g` through the external pointer, before `main`
struct H { int *m; int n; };
extern const H *gh;
static int boom = (*gh->m = 99, 0);
int use_boom() { return boom; }

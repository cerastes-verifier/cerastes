struct H { int *m; int n; };
extern const H **gpp;
static int boom = (*(*gpp)->m = 99, 0);
int use_boom() { return boom; }

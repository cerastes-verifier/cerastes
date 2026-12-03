static int g[4] = {1, 2, 3, 4};
int *f(void) { int *q = g + 5; return q; }

static int g[4] = {1, 2, 3, 4};
void set(int *p) { *p = 7; }
void f(void) { set(g + 5); }

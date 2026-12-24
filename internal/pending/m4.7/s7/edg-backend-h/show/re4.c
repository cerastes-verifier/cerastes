int g = 0;
int *realloc(int *p, unsigned long n) { g = 1; (void)n; return p; }
int main(void) { static int c; (void)realloc(&c, 4); return g == 1 ? 0 : 1; }

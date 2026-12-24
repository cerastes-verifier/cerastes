static int cell;
int *realloc(int *p, unsigned long n) { (void)n; return &cell; }
int f(int *p) { *p = 1; int *q = realloc(p, 4); *q = 2; return *p; }
int main(void) { return f(&cell) == 2 ? 0 : 1; }

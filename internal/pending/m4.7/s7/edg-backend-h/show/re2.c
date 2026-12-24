int *realloc(int *p, unsigned long n) { (void)n; return p; }
int main(void) { int c = 4; int *q = realloc(&c, 4); c = 5; *q = 7; return c == 7 ? 0 : 1; }

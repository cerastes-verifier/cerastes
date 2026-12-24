static int g = 0;
static int *realloc(int *p, unsigned long n) { g = 1; return p; }
int main(void) { static int c = 4; int *q = realloc(&c, 4); c = 5; return (*q == 5 && g == 1) ? 0 : 1; }

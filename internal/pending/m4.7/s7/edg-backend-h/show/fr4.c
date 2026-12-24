static int g = 0;
static int cell;
static void free(int *p) { g = *p; }
__attribute__((noinline)) static void use(int *x) { *x = 5; free(x); }
int main(void) { use(&cell); return g == 5 ? 0 : 1; }

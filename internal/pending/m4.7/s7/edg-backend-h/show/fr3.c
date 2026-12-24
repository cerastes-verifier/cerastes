typedef __SIZE_TYPE__ size_t;
void *malloc(size_t);
static int g = 0;
static void free(int *p) { g = *p; }
int main(void) { int *x = malloc(sizeof(int)); if (!x) return 2; *x = 5; free(x); return g == 5 ? 0 : 1; }

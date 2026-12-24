static int g = 0;
static void free(int *p) { g = *p; }
int main(void) { static int *volatile q; int x = 5; q = &x; free(&x); return g == 5 ? 0 : 1; }

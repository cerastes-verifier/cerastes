static int memmove(int x) { return x; }
typedef int op(int);
op* get(void) { return memmove; }
static void shift(int *a, int n) { for (int k = 0; k < n; ++k) { a[k] = a[k + 1]; } }
int main(void) { int a[65] = {0}; a[1] = 1; shift(a, 64); return a[0] == 1 && get()(0) == 0 ? 0 : 1; }

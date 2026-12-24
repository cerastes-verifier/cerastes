int memmove = 0;
__attribute__((noinline)) static void shift(int *a, int n) { for (int i = 0; i < n; ++i) { a[i] = a[i + 1]; } }
int main(void) { int a[65] = {0}; a[1] = 1; shift(a, 64); return a[0] == 1 ? 0 : 1; }

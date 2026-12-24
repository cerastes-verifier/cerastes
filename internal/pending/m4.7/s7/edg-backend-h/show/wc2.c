unsigned long wcslen(const int *s) { (void)s; return 0; }
__attribute__((noinline)) unsigned long len(const int *s) { unsigned long n = 0; while (s[n] != 0) ++n; return n; }
int main(void) { static int a[4] = {1, 2, 3, 0}; return len(a) == 3 ? 0 : 1; }

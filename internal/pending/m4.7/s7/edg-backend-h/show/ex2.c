static int n = 0;
static void _Exit(int x) { n = x; }
__attribute__((noinline)) static int f(void) { _Exit(3); return n; }
int main(void) { return f() == 3 ? 0 : 1; }

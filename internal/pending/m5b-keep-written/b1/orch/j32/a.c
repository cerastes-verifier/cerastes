int f(int);
int x;
int h(void) { int b[sizeof(f(1)) / sizeof(int)] = {0}; int n = (int)sizeof(f(2)); return b[0] + n; }
int k(void) { return (int)sizeof(x++); }

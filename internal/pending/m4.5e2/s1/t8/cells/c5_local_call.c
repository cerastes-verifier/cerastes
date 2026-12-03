void set(int *p) { *p = 7; }
void f(void) { int a[4] = {1, 2, 3, 4}; set(a + 5); }

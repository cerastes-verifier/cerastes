#include <stdio.h>
static int f(int a, char **b) { (void)a; (void)b; printf("%zu %s|%zu %s|%zu %s\n", sizeof(__PRETTY_FUNCTION__), __PRETTY_FUNCTION__, sizeof(__FUNCTION__), __FUNCTION__, sizeof(__func__), __func__); return 0; }
int main(void) { return f(0, 0); }

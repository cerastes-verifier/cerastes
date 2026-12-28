#include <stdlib.h>
#define PRE(...) [[cerastes::requires(__VA_ARGS__)]]
#define POST(...) [[cerastes::ensures(__VA_ARGS__)]]
int f(int *p) PRE(cerastes::owns(*p)) POST(cerastes::owns(*p) && *p == 1) { *p = 1; return 0; }
int main() { return 0; }

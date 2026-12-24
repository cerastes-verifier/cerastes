#include <cerastes.h>
__attribute__((null_terminated_string_arg(1))) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

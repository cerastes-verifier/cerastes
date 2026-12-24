#include <cerastes.h>
__attribute__((no_stack_protector)) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

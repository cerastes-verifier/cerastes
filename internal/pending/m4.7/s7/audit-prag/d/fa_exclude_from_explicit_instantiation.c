#include <cerastes.h>
__attribute__((exclude_from_explicit_instantiation)) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

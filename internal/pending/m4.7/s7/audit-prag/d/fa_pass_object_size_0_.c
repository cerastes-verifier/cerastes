#include <cerastes.h>
__attribute__((pass_object_size(0))) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

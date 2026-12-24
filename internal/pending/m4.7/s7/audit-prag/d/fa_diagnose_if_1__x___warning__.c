#include <cerastes.h>
__attribute__((diagnose_if(1,"x","warning"))) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

#include <cerastes.h>
__attribute__((zero_call_used_regs("all"))) int f(int x) CERASTES_ENSURES(1 == 1);
int main(void) { f(1); return 0; }

#include <cerastes.h>
#include <stdlib.h>

[[noreturn]] void die(int c) { (void)c; abort(); }
void call(void (*f)(int)) CERASTES_REQUIRES(f != NULL) { f(4); }
int main(void) { call(die); return 0; }

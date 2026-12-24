#include <cerastes.h>
enum E { A, B }; void f(void) { (void)sizeof(enum __attribute__((packed)) E *); }
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(enum E); }

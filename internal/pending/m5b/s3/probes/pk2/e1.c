#include <cerastes.h>
enum E; void f(void) { (void)sizeof(enum __attribute__((packed)) E *); }
enum E { A, B };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(enum E); }

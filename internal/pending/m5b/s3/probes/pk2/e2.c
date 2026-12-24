#include <cerastes.h>
extern enum __attribute__((packed)) E *ge; enum E { A, B };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(enum E); }

#include <cerastes.h>
struct s { int a; int b; };
int f(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof (struct s){1, 2}; }
int main(void) { return f(); }

int f(int); 
#include <stdio.h>
enum color { RED, GREEN, BLUE };
enum neg { NA = -1, NB };
int eq(enum color c) { return c == +NA; }
int gt(enum color c) { return c > +NA; }
int main(void) { printf("eq %d gt %d\n", eq(GREEN), gt(GREEN)); }

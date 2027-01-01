#include <cerastes.h>
int main(void) { bool b = 1; int x = 3; b = x & 2; 
CERASTES_CHECK(b == 1);
CERASTES_CHECK((b & 2) == 2);
return 0; }

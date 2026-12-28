char CERASTES_H(int x);
#include <stdlib.h>
_Static_assert(sizeof(CERASTES_H(1)) == 1, "B_NO_CALL_LEFT");
_Static_assert(sizeof(CERASTES_H(1)) == 4, "B_CALL_OF_THE_PROGRAMS_FUNCTION");

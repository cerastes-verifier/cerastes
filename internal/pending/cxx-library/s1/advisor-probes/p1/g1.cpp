#define VLIBC_CSTDLIB
#include <cstdlib>
#ifdef EXIT_FAILURE
#error ARM_HAS_EXIT_FAILURE
#else
#error ARM_NO_EXIT_FAILURE
#endif

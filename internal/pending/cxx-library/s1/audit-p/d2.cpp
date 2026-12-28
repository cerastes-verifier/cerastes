#include <string.h>
#define NE(e) (noexcept(e) ? 1ULL : 0ULL)
char (*fp)[1 + (NE(std::strlen("")) | NE(::strlen("")) << 1)] = 1;

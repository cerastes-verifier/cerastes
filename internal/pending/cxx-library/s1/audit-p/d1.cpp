#include <stdlib.h>
#define NE(e) (noexcept(e) ? 1ULL : 0ULL)
char (*fp)[1 + (NE(std::abs(1)) | NE(std::malloc(1)) << 1 | NE(::abs(1)) << 2 | NE(::malloc(1)) << 3 | NE(abs(1)) << 4)] = 1;

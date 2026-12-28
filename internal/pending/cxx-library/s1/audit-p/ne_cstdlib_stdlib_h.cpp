#include <cstdlib>
#include <stdlib.h>
#define NE(e) (noexcept(e) ? 1ULL : 0ULL)
char (*fp)[1 + (NE(::abs(1)) | NE(::labs(1L)) << 1 | NE(::llabs(1LL)) << 2 | NE(::malloc(1)) << 3 | NE(::calloc(1,1)) << 4 | NE(::free(nullptr)) << 5 | NE(::abort()) << 6 | NE(::exit(0)) << 7 | NE(::_Exit(0)) << 8 | NE(std::abs(1)) << 9 | NE(std::malloc(1)) << 10 | NE(::atoi("")) << 11 | NE(::rand()) << 12)] = 1;

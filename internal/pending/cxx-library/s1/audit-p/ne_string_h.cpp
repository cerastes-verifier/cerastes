#include <string.h>
#define NE(e) (noexcept(e) ? 1ULL : 0ULL)
char (*fp)[1 + (NE(::strlen("")) | NE(::memcpy(nullptr,nullptr,0)) << 1 | NE(::memset(nullptr,0,0)) << 2 | NE(::memcmp(nullptr,nullptr,0)) << 3 | NE(::strcmp("","")) << 4 | NE(::strcpy(nullptr,nullptr)) << 5 | NE(::strncmp("","",0)) << 6 | NE(::strncpy(nullptr,nullptr,0)) << 7 | NE(::strchr("",0)) << 8 | NE(std::strlen("")) << 9)] = 1;

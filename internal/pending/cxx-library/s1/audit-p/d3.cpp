#define NE(e) (noexcept(e) ? 1ULL : 0ULL)
char (*fp)[1 + (NE(std::strlen("")) | NE(std::abs(1)) << 1 | NE(std::malloc(1)) << 2)] = 1;

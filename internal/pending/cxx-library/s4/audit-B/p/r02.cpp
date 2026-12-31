#include <cerastes.h>
#include <cstddef>

#ifdef _GLIBCXX_PARALLEL
int y = 1;
#else
int y = 0;
#endif
int main() { return 0; }

#include <cstdlib>
#if defined offsetof || defined unreachable
#error LEAK_BEFORE
#endif
#include <cstddef>
#ifndef offsetof
#error LOST_offsetof
#endif
std::ptrdiff_t d; std::max_align_t m; std::size_t z; std::nullptr_t np; void* q = NULL;
#error ARM_REACHED_END

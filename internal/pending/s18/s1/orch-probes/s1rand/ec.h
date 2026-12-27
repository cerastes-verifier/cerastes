#include <cerastes.h>
enum class e;
int f(enum e *p) CERASTES_REQUIRES(p != nullptr);

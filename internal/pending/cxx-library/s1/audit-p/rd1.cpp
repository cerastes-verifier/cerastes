#include <cmath>
extern "C" { long labs(long __j); }
struct one { char c; }; struct two { char c[2]; };
one pick(long (*)(long) noexcept); two pick(long (*)(long));
char (*fp)[sizeof(pick(&labs))] = 1;

#define _STDLIB_H_
#define _GLIBCXX_STDLIB_H
#include <stdlib.h>
#ifdef NULL
char (*fp)[1] = 1;
#else
char (*fp)[2] = 1;
#endif

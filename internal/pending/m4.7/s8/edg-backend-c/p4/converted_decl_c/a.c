#include "h.h"
typedef int *get_fn(void);
void use(void) { get_fn *f = where; (void)f; }

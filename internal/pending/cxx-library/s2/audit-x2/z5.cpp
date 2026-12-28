#include <cerastes.h>
#include <string>
void log_all(const char* name, int (*exit)(int), int err);
struct S { int (*exit)(int); };
typedef int (*abort_fn)(int abort);
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

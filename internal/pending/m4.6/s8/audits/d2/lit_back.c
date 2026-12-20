#include <cerastes.h>
#include <stddef.h>
const char *name(void)
{
  return "abc";
}

int take(const char *p)
{
  (void)p;
  return 0;
}

int returned_passed(void)
{
  const char *p = name();
  return take(p);
}

int returned_compared(void)
{
  const char *p = name();
  const char *q = name();
  return p == q;
}

void put(const char **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  const char *p = "abc";
  *out = p;
}

int memory_passed(const char **slot)
    CERASTES_REQUIRES(cerastes_owns(*slot))
    CERASTES_ENSURES(cerastes_owns(*slot))
{
  put(slot);
  const char *p = *slot;
  return take(p);
}

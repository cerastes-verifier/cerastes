#include <assert.h>
extern unsigned long use(const char *s);
const char *g = "glob";
char ga[] = "ga";
char gb[8] = "gb";
char gc[2] = "ab";
int f(int i)
{
    const char *p = "loc";
    char la[] = "la";
    char lb[6] = "lb";
    char lc[2] = "xy";
    static char sa[] = "sa";
    static char sb[5] = "sb";
    char c1 = "abc"[1];
    char c2 = "abc"[i];
    const char *q = "ab" "c";
    const char *z = "a\0b";
    use("arg");
    assert(i > 0);
    _Static_assert(1, "msg");
    return p[0] + la[0] + lb[0] + lc[0] + sa[0] + sb[0] + c1 + c2 + q[0] + z[0] + (int)sizeof("abc");
}
void dep(void) __attribute__((deprecated("old")));
void sec(void) __attribute__((section("xx")));
const char *u8s = u8"u8";

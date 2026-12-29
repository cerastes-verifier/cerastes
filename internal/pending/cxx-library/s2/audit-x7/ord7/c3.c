#include <cerastes.h>
#include <ctype.h>
int tolower(int c) CERASTES_REQUIRES(c >= 0 && c <= 127) CERASTES_ENSURES(r, r >= 0);
struct s { int m_c; };
#define FIELD(o, f) o.m_##f
#define SAME(a, b) (tolower(a) == tolower(b))
static int f(struct s v) CERASTES_REQUIRES(v.m_c >= 0 && v.m_c <= 127) { return SAME(FIELD(v, c), 'a'); }
static int g(struct s v) CERASTES_REQUIRES(v.m_c >= 0 && v.m_c <= 127) { return tolower(FIELD(v, c)) == 'a'; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}

enum E { A = 7051, B = 7052, C = 7053 };
enum I { I0, I1, I2 };
struct P { int a; int b; };
#define SZ 8101
#define PSZ (8102)
typedef __SIZE_TYPE__ size_t;
int f(int n)
{
    int a1[SZ]; int a2[PSZ]; int a3[8103u]; int a4['a']; int a5[(8104)]; int a6[I2]; int a7[B];
    int c1[2] = (int[2]){ 1, 2 };
    char c2[] = (char[]){ "abc" };
    char c3[4] = { "def" };
    char c4[] = ("ghi");
    char c5[2] = "jk";
    int d1 = 1 ? __generic(1.0,,, 11, 12, 13,,,) : 3;
    const char *e1 = 1 ? "lmn" : "opq";
    const char *e2 = (0, "rst");
    const char *e3 = __extension__ "uvw";
    const char *e4 = _Generic(0, int: "xyz", default: "zyx");
    const char *e5 = __builtin_choose_expr(1, "c01", "c02");
    const char *e6 = __generic(1.0,,, "c03", "c04", "c05",,,);
    int v1 = __generic(1.0,,, n, a1[0], a2[0],,,);
    struct P v2 = __generic(1.0,,, ((struct P){ 1, 2 }), ((struct P){ 3, 4 }), ((struct P){ 5, 6 }),,,);
    int v3 = "c06"[__generic(1.0,,, I1, I2, I0,,,)];
    int v4 = n + __imag__ B; int v5 = n + __real__ B; int v6 = n + __real__ I1;
    int v7 = n + (n ?: B); int v8 = n + (I1 ?: I2);
    size_t s1 = sizeof(__generic(1.0,,, "c07", "c0008", "c9",,,));
    return n + __generic(1.0,,, (int){ 8201 }, 1, 2,,,);
}
static const char g1[] = { "s01" }; static char g2[2][4] = { "s02", { "s03" } };
struct S { char s[4]; const char *p; } g3 = { "s04", "s05" }, g4 = { __extension__ "s06", 1 ? "s07" : "s08" };
char g5[] = __extension__ "s09";
char g6[] = _Generic(0, int: "s10", default: "s1");
static int h1[2] = (int[2]){ 21, 22 };
static int h2[2] = (int[2]){ sizeof(long) - 7, 22 };

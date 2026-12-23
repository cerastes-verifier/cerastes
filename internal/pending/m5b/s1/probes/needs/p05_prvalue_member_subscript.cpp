// LOOK (--il_display, --cerastes_walk, cerastes verify, pin vs merged): 78f95ecec8 (member of a class prvalue) and dba3b930f3 (element of an array prvalue) are xvalues in clang mode from the merged front end (the pin excludes clang mode at cmd_line.c): value categories in L1..L3, any new enk_temp_init, walker tags and verify verdicts.
struct S { int m; int a[3]; };
S make(int n) { return S{n, {1, 2, 3}}; }
int f(int i)
{
    int x = make(i).m;             // L1
    int y = make(i).a[1];          // L2
    int z = make(i).a[i];          // L3
    return x + y + z;
}

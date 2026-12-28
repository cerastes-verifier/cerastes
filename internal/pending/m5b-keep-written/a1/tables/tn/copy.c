typedef int A3[1 + 2];
_Atomic int at[2 + 2];
void f(void)
{
    const A3 c = {1};
    typeof_unqual(c) d;
    int m[][3] = {{1}, {2}};
    int k = sizeof(int[2 + 1]) + sizeof(typeof(int[4 * 1]));
}

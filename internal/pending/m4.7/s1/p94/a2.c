typedef int F(int x);
F *g_file;
F f_by_typedef;                       /* a function declared through the typedef */
F f_by_typedef2;
int f_by_typedef2(int x) { return x; }
int by_fn(F p) { return 0; }          /* a parameter of function type: adjusted to a pointer */
int by_rfn(int p(int x)) { return 0; }
void blk(void)
{
    extern int (*g_file)(int x);      /* a block-scope redeclaration with another spelling */
    extern F *g_blk;
    void twice_blk(F *q);
    void twice_blk(int (*q)(int x));
    int (*r)(int x) = g_file;
    (void)r;
}
extern int (*g_blk)(int x);
void use_twice(void) { extern void twice_blk(int (*q)(int x)); twice_blk(0); }

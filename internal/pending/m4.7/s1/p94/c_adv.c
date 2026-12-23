typedef int F(int x);
typedef long G(long x);
int f(int x);
int g(int x);
long h(long x);
void take(F *p);
F *s1 = (F *)(void *)f;
F *s2 = (F *)(long)f;
F *s3 = (F *)(G *)f;
F *s4 = (F *)h;
F *s5 = 1 ? f : g;
F *s7 = __builtin_choose_expr(1, f, g);
F *s8 = _Generic(0, int: f);
F *s9 = (F *){f};
F *s10 = (void *)f;
F *s11 = __extension__ f;
void sites(F *p)
{
    take((F *)(void *)f);
    take((F *)(long)f);
    take((F *)(G *)f);
    take((F *)h);
    take(1 ? f : g);
    take(__builtin_choose_expr(1, f, g));
    take(_Generic(0, int: f));
    take((F *){f});
    take((void *)f);
    take(__extension__ f);
    p = (0, f);
    p = ({ f; });
    p = __builtin_expect(f, f);
    (void)p;
}

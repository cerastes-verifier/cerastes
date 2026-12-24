int *generic_(void)
{
    static int s_generic;
    return &_Generic(0, int: s_generic, default: s_generic);
}
int *choose(void)
{
    static int s_choose;
    return &__builtin_choose_expr(1, s_choose, s_choose);
}
int *generic_init(void)
{
    static int s_generic_init;
    int *p = &_Generic(0, default: s_generic_init);
    return p;
}
int main(void)
{
    int *a = generic_();
    int *b = choose();
    *a = 3;
    *b = 4;
    return *generic_() == 3 && *choose() == 4 && *generic_init() == 0 ? 0 : 1;
}

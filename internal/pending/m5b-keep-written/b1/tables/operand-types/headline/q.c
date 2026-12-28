#define SAME(e, T) _Static_assert(__builtin_types_compatible_p(__typeof__(e) *, __typeof__(T) *), #e " is " #T)
void f(const char cs[], const char *cp, const int ci[4], volatile int vi[], const char cc[3]) {
    SAME(cs, const char *);
    SAME(*cs, const char);
    SAME(cs[0], const char);
    SAME(*cp, const char);
    SAME(*(cs + 0), const char);
    SAME(&cs[0], const char *);
    SAME(*ci, const int);
    SAME(*vi, volatile int);
    SAME(*cc, const char);
    SAME(cs, char *);
    SAME(*cs, char);
}

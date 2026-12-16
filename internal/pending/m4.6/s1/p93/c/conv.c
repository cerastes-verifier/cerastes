void take(void *p);
void take_c(const void *p);
void g(char *c, void *v, const void *cv, const char *cc)
{
    take(c);
    take((void *)c);
    take_c(cc);
    char *d = v;
    char *e = (char *)v;
    const char *f = cv;
    const char *h = (const char *)cv;
    (void)d; (void)e; (void)f; (void)h;
}

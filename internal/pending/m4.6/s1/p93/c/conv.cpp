void take(void *p);
void take_c(const void *p);
void g(char *c, void *v, const void *cv, const char *cc)
{
    take(c);
    take(static_cast<void *>(c));
    take((void *)c);
    take_c(cc);
    char *e = static_cast<char *>(v);
    char *e2 = (char *)v;
    const char *h = static_cast<const char *>(cv);
    (void)e; (void)e2; (void)h;
}

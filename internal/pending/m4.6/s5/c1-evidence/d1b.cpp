int use(const char *p);
template <class T> int tf(T)
{
    return use("tpl");
}
int dflt(const char *s = "dfl");
int caller(void)
{
    int r = tf(1) + tf(2.0) + tf(3);
    r += dflt() + dflt();
    return r;
}

int f(void)
{
    static_assert(1, "msg");
    char s[] = "abc";
    const char *fi = __FILE__;
    const char *fn = __func__;
    return s[0] + fi[0] + fn[0];
}

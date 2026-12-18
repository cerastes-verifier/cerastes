#if HAVE
int a = 1;
#endif
#if P(include)("dmac.c")
int b = 1;
#endif

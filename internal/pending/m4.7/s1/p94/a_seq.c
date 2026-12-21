typedef int F(int x);
typedef int (*FP)(int x);
typedef F G;
void p_t(F *p) { (void)p; }
void p_r(int (*p)(int x)) { (void)p; }
void p_p(FP p) { (void)p; }
void p_g(G *p) { (void)p; }
void p_tt(F **p) { (void)p; }

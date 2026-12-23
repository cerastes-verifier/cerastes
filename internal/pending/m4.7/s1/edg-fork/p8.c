typedef int F(int x) [[edg::r_tpre(x > 0)]];
extern F *p1; extern int (*p1)(int);
extern int (*p2)(int); extern F *p2;
extern int (*p3)(int y); extern F *p3;

struct D { int v = 7; };
int df(D d = D()) { return d.v; }
int f() { return df(); }
